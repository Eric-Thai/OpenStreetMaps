#pragma once

#include <iostream>
#include <map>
#include <set>
#include <unordered_map>
#include <vector>

using namespace std;

/// @brief Simple directed graph using an adjacency list.
/// @tparam VertexT vertex type
/// @tparam WeightT edge weight type
template <typename VertexT, typename WeightT>
class graph {
 private:
  unordered_map<VertexT, unordered_map<VertexT, WeightT>> list;

  // vector<VertexT> nodes;
  // vector<unordered_map<VertexT, WeightT>> edges;

 public:
  /// Default constructor
  graph() {
    list.reserve(64);

    // nodes.reserve(32);
    // edges.reserve(32);
  }

  /// @brief Add the vertex `v` to the graph, must typically be O(1).
  /// @param v
  /// @return true if successfully added; false if it existed already
  bool addVertex(VertexT v) {
    auto [vertex, inserted] = list.insert({v, unordered_map<VertexT, WeightT>()});
    return inserted;
  }

  /// @brief Add or overwrite directed edge in the graph, must typically be
  /// O(1).
  /// @param from starting vertex
  /// @param to ending vertex
  /// @param weight edge weight / label
  /// @return true if successfully added or overwritten;
  ///         false if either vertices isn't in graph
  bool addEdge(VertexT from, VertexT to, WeightT weight) {
    if (list.count(from) == 0 || list.count(to) == 0)
      return false;

    list[from].insert_or_assign(to, weight);
    return true;
  }

  /// @brief Maybe get the weight associated with a given edge, must typically
  /// be O(1).
  /// @param from starting vertex
  /// @param to ending vertex
  /// @param weight output parameter
  /// @return true if the edge exists, and `weight` is set;
  ///         false if the edge does not exist
  bool getWeight(VertexT from, VertexT to, WeightT& weight) const {
    try {
      weight = list.at(from).at(to);
    } catch (out_of_range e) {
      return false;
    }

    return true;
  }

  /// @brief Get the out-neighbors of `v`. Must run in at most O(|V|).
  /// @param v
  /// @return vertices that v has an edge to
  set<VertexT> neighbors(VertexT v) const {
    set<VertexT> S;
    unordered_map<VertexT, WeightT> neighbors = list.at(v);
    for (const auto& neighbor : neighbors)
      S.insert(neighbor.first);
    return S;
  }

  /// @brief Return a vector containing all vertices in the graph
  vector<VertexT> getVertices() const {
    vector<VertexT> vertices;
    vertices.reserve(list.size());

    for (const auto& vertex : list) {
      vertices.push_back(vertex.first);
    }
    return vertices;
  }

  /// @brief Get the number of vertices in the graph. Runs in O(1).
  size_t numVertices() const {
    return list.size();
  }

  /// @brief Get the number of directed edges in the graph. Runs in at most
  /// O(|V|), but should be O(1).
  size_t numEdges() const {
    size_t edges = 0;
    for (const auto& vertex : list)
      edges += vertex.second.size();
    return edges;
  }
};
