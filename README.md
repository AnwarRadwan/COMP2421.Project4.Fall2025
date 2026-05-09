# Network Packet Routing System (Dijkstra + BFS)

## 📌 Description
This project simulates a network routing system where routers are represented as nodes in a graph and connections between them are represented as weighted edges (latency in milliseconds).

The system calculates the shortest path between a source router and a destination router using both Dijkstra’s algorithm and Breadth-First Search (BFS).

---

## 🌐 Graph Representation
- Nodes → Routers
- Edges → Network links
- Weights → Latency (ms)
- Representation → Adjacency Matrix

---

## 📥 Input File
The graph is built from a file named:
routers.txt

---

## 📊 Input Format
From-To-Latency
A-B-10
A-C-15
B-D-12
B-E-15
B-F-30
C-E-10
D-E-2
D-F-1
E-F-5

---

## ⚙️ Features
- Load network graph from file
- Set source router
- Set destination router
- Compute shortest path using:
  - Dijkstra’s Algorithm
  - Breadth-First Search (BFS)
- Display full path and total cost
- Save results to file

---

## 🧠 Algorithms Used

### 🔵 Dijkstra’s Algorithm
- Finds the minimum cost path based on latency weights
- Guarantees optimal shortest path

### 🟢 BFS Algorithm
- Finds shortest path in terms of number of hops
- Ignores weights (latency)

---

## 🖥️ Menu System
1. Load routers (construct graph from file)
2. Enter source router
3. Enter destination router and display:
   - Shortest path using Dijkstra
   - Shortest path using BFS
   - Total cost for each
4. Exit (save results to file)

---

## 📤 Output Example
Shortest path from A to F is:

Dijkstra: A -> B -> D -> F with total cost = 23
BFS: A -> B -> F with total cost = 40

---

## 💾 Output File
On exit, results are saved to:
shortest_distance.txt

---

## ⚙️ Implementation Details
- Graph implemented using adjacency matrix
- Priority-based traversal for Dijkstra
- Queue-based traversal for BFS
- Path reconstruction using parent tracking

---

## 🚀 How to Run
```bash
gcc main.c graph.c dijkstra.c bfs.c -o router
./router
