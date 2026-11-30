# OpenStreetMaps

# Introduction
This is the sixth and last project for CS 251 (Data Structures). The goal of this project was to implement a graph data structure in C++ that we can use to map out routes on UIC campus. Implementation used a 3rd-party library to load a JSON file with map data of campus and ran it through a simple Dijkstra algorithm.

# Implementation and Testing
For this project, we specifically implemented a directed and weighted graph data structure, meaning a graph with edges going in one direction along with weights that can represent time, distance, cost, etc. This was achieved through a map of nodes along with a map for its neighboring edges and their corresponding weights. This project was unique for the case that I had to really think about the time complexity for operations involving the map. The tests provided to me required that all operations were at least O(1) amortized or else it would take forever to run. In the end, I managed to make it efficient enough to pass the tests and ultimately run the map directions website just fine.

# Usage
For this project, we've only considered data involving the campus of UIC but you may try to get your own data for other regions if necessary. To use this program, run "make run_server" in the cloned directory where it will then provide a link to a local website, Control left click on the link to open it into your browser. Once on the website, you can search for individual places on campus or click on the "Route" tab to map out the shortest path between two places on campus. See below for an example.

# Example Route
<img width="478" height="135" alt="Screenshot 2026-11-27 134121" src="https://github.com/user-attachments/assets/d4fa5037-c550-4c11-b4e1-ff6e2306fb72" />
<img width="833" height="377" alt="Screenshot 2026-11-27 134114" src="https://github.com/user-attachments/assets/cab06b41-46ff-438a-afe3-6ff08ec8e22d" />

# Video Usage Example
[OSM Introduction](https://youtu.be/ZEmzrxqZ6ts)
