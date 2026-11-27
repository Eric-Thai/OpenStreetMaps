#include "application.h"

#include <iostream>
#include <limits>
#include <map>
#include <queue> // priority_queue
#include <set>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "dist.h"
#include "graph.h"

// #define INCLUDE_NLOHMANN_JSON_HPP_
#include "json.hpp"

using namespace std;

class prioritize {
 public:
  bool operator()(const pair<long long, double>& p1,
                  const pair<long long, double>& p2) const {
    return p1.second > p2.second;
  }
};

double INF = numeric_limits<double>::max();

void buildGraph(istream &input, graph<long long, double> &g,
                vector<BuildingInfo> &buildings,
                unordered_map<long long, Coordinates> &coords) {
  using nlohmann::json;

  json data = json::parse(input);
  
  buildings.reserve(data.at("buildings").size());
  for (const auto& building_info : data["buildings"]) {
    Coordinates location;
    location.lat  = building_info.at("lat").get<double>();
    location.lon  = building_info.at("lon").get<double>();
    
    BuildingInfo building;
    building.location = location;
    building.id       = building_info.at("id").get<long long>();
    building.abbr     = building_info.value("abbr", "");
    building.name     = building_info.value("name", "");

    g.addVertex(building.id);
    buildings.push_back(std::move(building));
  }

  coords.reserve(data.at("waypoints").size());
  for (const auto& waypoint_info : data["waypoints"]) {
    Coordinates location;
    location.lat  = waypoint_info.at("lat").get<double>();
    location.lon  = waypoint_info.at("lon").get<double>();
    long long id  = waypoint_info.at("id").get<long long>();

    for (BuildingInfo building : buildings) {
      double distance = distBetween2Points(location, building.location);
      if (distance < 0.036) {
        g.addEdge(building.id, id, distance);
        g.addEdge(id, building.id, distance);
      }
    }

    g.addVertex(id);
    coords.insert({id, location});
  }

  // Construct graph with nodes (i.e. buildings, waypoints) with edges
  // to other nodes storing the distances as weights in the graph.
  for (const auto& footway: data["footways"]) {
    vector<long long> ids = footway.get<vector<long long>>();

    for (size_t index = 0; index + 1 < ids.size(); index++) {
      long long id_1 = ids[index];
      long long id_2 = ids[index + 1];
      Coordinates c1 = coords[id_1];
      Coordinates c2 = coords[id_2];
      double distance = distBetween2Points(c1, c2);
      g.addEdge(id_1, id_2, distance);
      g.addEdge(id_2, id_1, distance);
    }

    for (size_t index = 0; index < ids.size(); index++) {
      for (BuildingInfo building : buildings) {
        long long id = ids[index];
        Coordinates coordinates = coords[id];
        double distance = distBetween2Points(coordinates, building.location);
        if (distance < 0.036) {
          g.addEdge(building.id, id, distance);
          g.addEdge(id, building.id, distance);
        }
      }
    }
  }
}

BuildingInfo getBuildingInfo(const vector<BuildingInfo> &buildings,
                             const string &query) {
  for (const BuildingInfo &building : buildings) {
    if (building.abbr == query) {
      return building;
    } else if (building.name.find(query) != string::npos) {
      return building;
    }
  }
  BuildingInfo fail;
  fail.id = -1;
  return fail;
}

BuildingInfo getClosestBuilding(const vector<BuildingInfo> &buildings,
                                Coordinates c) {
  double minDestDist = INF;
  BuildingInfo ret = buildings.at(0);
  for (const BuildingInfo &building : buildings) {
    double dist = distBetween2Points(building.location, c);
    if (dist < minDestDist) {
      minDestDist = dist;
      ret = building;
    }
  }
  return ret;
}

vector<long long> dijkstra(const graph<long long, double> &G, long long start,
                           long long target,
                           const set<long long> &ignoreNodes) {
  
  if (start == target)
    return vector<long long>{start};

  priority_queue<pair<long long, double>,
                 vector<pair<long long, double>>,
                 prioritize> worklist;
                 
  const long long NO_PREVIOUS = numeric_limits<long long>::max();
  map<long long, pair<long long, double>> vertices;
  for (long long vertex : G.getVertices()) {
    vertices.insert({vertex, make_pair(NO_PREVIOUS, INF)});
  }

  vertices.at(start) = make_pair(NO_PREVIOUS, 0.0);

  set<long long> visited_vertices;
  worklist.push(make_pair(start, 0));
  while (!worklist.empty()) {
    const auto [vertex, distance] = worklist.top();
    worklist.pop();

    const auto [_, inserted] = visited_vertices.insert(vertex);
    if (!inserted) continue;

    if (vertex == target)
      break;

    for (long long neighbor : G.neighbors(vertex)) {
      double neighbor_distance = 0.0;
      if (!G.getWeight(vertex, neighbor, neighbor_distance))
        continue;
      neighbor_distance += distance;

      if (neighbor != start && neighbor != target && ignoreNodes.count(neighbor))
        continue;
      
      if (visited_vertices.count(neighbor)) { 
        continue;
      }

      auto [v, d] = vertices[neighbor];
      if (neighbor_distance < d) {
        vertices[neighbor] = make_pair(vertex, neighbor_distance);
        worklist.push(make_pair(neighbor, neighbor_distance));
      }      
    }
  }

  auto [_, target_distance] = vertices.at(target);
  if (target_distance == INF)
    return vector<long long>{};

  vector<long long> reverse_path;
  reverse_path.reserve(G.numVertices());
  long long previous = numeric_limits<long long>::max();
  long long current = target;
  while (previous != start) {
    auto [vertex, distance] = vertices[current];
    reverse_path.push_back(current);
    previous = current;
    current = vertex;
  }

  vector<long long> path;
  path.reserve(G.numVertices());
  for (int i = reverse_path.size() - 1; i >= 0; i--) {
    path.push_back(reverse_path[i]);
  }

  return path;
}

double pathLength(const graph<long long, double> &G,
                  const vector<long long> &path) {
  double length = 0.0;
  double weight;
  for (size_t i = 0; i + 1 < path.size(); i++) {
    bool res = G.getWeight(path.at(i), path.at(i + 1), weight);
    if (!res) {
      return -1;
    }
    length += weight;
  }
  return length;
}

void outputPath(const vector<long long> &path) {
  for (size_t i = 0; i < path.size(); i++) {
    cout << path.at(i);
    if (i != path.size() - 1) {
      cout << "->";
    }
  }
  cout << endl;
}

// Honestly this function is just a holdover from an old version of the project
void application(const vector<BuildingInfo> &buildings,
                 const graph<long long, double> &G) {
  string person1Building, person2Building;

  set<long long> buildingNodes;
  for (const auto &building : buildings) {
    buildingNodes.insert(building.id);
  }

  cout << endl;
  cout << "Enter person 1's building (partial name or abbreviation), or #> ";
  getline(cin, person1Building);

  while (person1Building != "#") {
    cout << "Enter person 2's building (partial name or abbreviation)> ";
    getline(cin, person2Building);

    // Look up buildings by query
    BuildingInfo p1 = getBuildingInfo(buildings, person1Building);
    BuildingInfo p2 = getBuildingInfo(buildings, person2Building);
    Coordinates P1Coords, P2Coords;
    string P1Name, P2Name;

    if (p1.id == -1) {
      cout << "Person 1's building not found" << endl;
    } else if (p2.id == -1) {
      cout << "Person 2's building not found" << endl;
    } else {
      cout << endl;
      cout << "Person 1's point:" << endl;
      cout << " " << p1.name << endl;
      cout << " " << p1.id << endl;
      cout << " (" << p1.location.lat << ", " << p1.location.lon << ")" << endl;
      cout << "Person 2's point:" << endl;
      cout << " " << p2.name << endl;
      cout << " " << p2.id << endl;
      cout << " (" << p2.location.lon << ", " << p2.location.lon << ")" << endl;

      Coordinates centerCoords = centerBetween2Points(p1.location, p2.location);
      BuildingInfo dest = getClosestBuilding(buildings, centerCoords);

      cout << "Destination Building:" << endl;
      cout << " " << dest.name << endl;
      cout << " " << dest.id << endl;
      cout << " (" << dest.location.lat << ", " << dest.location.lon << ")"
           << endl;

      vector<long long> P1Path = dijkstra(G, p1.id, dest.id, buildingNodes);
      vector<long long> P2Path = dijkstra(G, p2.id, dest.id, buildingNodes);

      // This should NEVER happen with how the graph is built
      if (P1Path.empty() || P2Path.empty()) {
        cout << endl;
        cout << "At least one person was unable to reach the destination "
                "building. Is an edge missing?"
             << endl;
        cout << endl;
      } else {
        cout << endl;
        cout << "Person 1's distance to dest: " << pathLength(G, P1Path);
        cout << " miles" << endl;
        cout << "Path: ";
        outputPath(P1Path);
        cout << endl;
        cout << "Person 2's distance to dest: " << pathLength(G, P2Path);
        cout << " miles" << endl;
        cout << "Path: ";
        outputPath(P2Path);
      }
    }

    //
    // another navigation?
    //
    cout << endl;
    cout << "Enter person 1's building (partial name or abbreviation), or #> ";
    getline(cin, person1Building);
  }
}
