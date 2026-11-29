<div align="center">

# 🚚 RouteWise
### Smart Delivery & Route Optimization System

[![Language](https://img.shields.io/badge/Language-C%2B%2B11-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Course](https://img.shields.io/badge/Course-CL2001%20Data%20Structures-2EA44F?style=for-the-badge)](https://www.nu.edu.pk/)
[![STL Free](https://img.shields.io/badge/STL%20Containers-0%25%20(100%25%20Custom)-DC3545?style=for-the-badge)](#)
[![Status](https://img.shields.io/badge/Build-Work_In_Progress-success?style=for-the-badge)](#)

*An integrated, zero-STL console-based courier logistics and urban route-optimization engine built from scratch using custom linear, hierarchical, hash-based, and graph data structures.*

[Overview](#-project-overview) • [Architecture](#-system-architecture) • [Modules](#-core-modules) • [Quick Start](#-build--run-instructions) • [Demo Dataset](#-sample-demonstration-dataset) • [Complexity](#-time-complexity-analysis) • [Screenshots](#-screenshots)

</div>

---

## 📖 Project Overview

**RouteWise** solves the real-world operational bottlenecks of an urban courier company managing warehouses, delivery hubs, routine and urgent parcels, and dynamic road networks. Rather than showcasing isolated data structures, RouteWise unifies **8 core modules** under a centralized `Manager` controller—where every data structure solves a concrete logistics problem.

> **Strict Engineering Constraint:** All underlying data structures (Hash Table, Circular Queue, Binary Max-Heap, Linked List, Stack, BST, AVL Tree, Graph Adjacency List/Matrix) and graph algorithms (BFS, DFS, Dijkstra's, Prim's MST) are implemented **100% from scratch** using raw pointers and manual dynamic memory management—without using C++ STL containers (`vector`, `list`, `stack`, `queue`, `map`, `priority_queue`, `set`).

---

## 🏗 System Architecture

```text
                        ┌──────────────────────────┐
                        │        main.cpp          │
                        │   (Interactive CLI UI)   │
                        └────────────┬─────────────┘
                                     │
                        ┌────────────▼─────────────┐
                        │      Manager Class       │
                        │  (Central Orchestrator)  │
                        └──┬──────┬──────┬──────┬──┘
                           │      │      │      │
       ┌───────────────────┘      │      │      └───────────────────┐
       ▼                          ▼      ▼                          ▼
┌──────────────┐         ┌───────────────┐ ┌───────────────┐ ┌──────────────┐
│  Hash Table  │         │ Queues & Heap │ │  BST & AVL    │ │ CityNetwork  │
│ (O(1) Lookup)│         │(Normal/Urgent)│ │(Sorted Index) │ │(Graph L & M) │
└──────────────┘         └───────┬───────┘ └───────────────┘ └──────┬───────┘
                                 │                                  │
                        ┌────────▼────────┐               ┌─────────┼─────────┐
                        │ Stack & History │               ▼         ▼         ▼
                        │(Undo/LinkedList)│            ┌─────┐ ┌────────┐ ┌───────┐
                        └─────────────────┘            │BFS/ │ │Dijkstra│ │Prim's │
                                                       │ DFS │ │(Route) │ │ (MST) │
                                                       └─────┘ └────────┘ └───────┘
```

---

## 🧩 Core Modules & Data Structures

| Module | Feature | Custom Data Structure / Algorithm | Source Files |
| :--- | :--- | :--- | :--- |
| **Module 1** | **Parcel & Customer Management** | Dynamic Memory + **Hash Table** (Open Addressing / Probing) | `HashTable.h/.cpp`, `Parcel.h/.cpp` |
| **Module 2** | **Delivery Request & Dispatch** | **Circular Queue** (Normal FIFO) & **Binary Max-Heap** (Urgent Priority) | `Queue.h/.cpp` |
| **Module 3** | **Delivery History & Undo** | **Singly Linked List** (Completed Log) & **Array/Node Stack** (State Rollback) | `History.h/.cpp`, `Undo.h/.cpp` |
| **Module 4** | **Parcel Search & Balancing** | **Binary Search Tree (BST)** vs. **Self-Balancing AVL Tree** | `ParcelSearchTrees.h/.cpp` |
| **Module 5** | **City Road Network** | Weighted Graph (**Adjacency List** + **Adjacency Matrix**) | `CityNetwork.h/.cpp` |
| **Module 6** | **Network Exploration** | **BFS** (Custom Queue) & **DFS** (Custom Stack) + Reachability | `NetworkExploration.h/.cpp` |
| **Module 7** | **Shortest Delivery Route** | **Dijkstra's Shortest Path Algorithm** with Path Reconstruction | `ShortestRoute.h/.cpp` |
| **Module 8** | **Network Optimization** | **Prim's Minimum Spanning Tree (MST)** Algorithm | `NetworkOptimizer.h/.cpp` |

---

## 🚀 Build & Run Instructions

### Prerequisites
* **Compiler:** `g++` supporting C++11 or higher
* **Environment:** Linux, macOS, or Windows (WSL / Git Bash / MinGW)

### 1. Clone the Repository
```bash
git clone https://github.com/<your-username>/RouteWise.git
cd RouteWise
```

### 2. Compile All Modules
```bash
g++ *.cpp -o routewise
```

### 3. Run the Application
```bash
./routewise
```

---

## 🗺 Sample Demonstration Dataset

Use the dataset below during evaluation to test traversal, shortest-path routing, and MST generation:

### City Locations (8 Hubs)
`Warehouse` • `City Center` • `University` • `Hospital` • `Airport` • `Railway Station` • `Industrial Area` • `Residential Area`

### Bidirectional Road Network
| Source Hub | Destination Hub | Distance / Cost |
| :--- | :--- | :---: |
| `Warehouse` | `City Center` | `5 km` |
| `Warehouse` | `Industrial Area` | `7 km` |
| `City Center` | `University` | `6 km` |
| `City Center` | `Railway Station` | `4 km` |
| `University` | `Airport` | `7 km` |
| `University` | `Hospital` | `3 km` |
| `Hospital` | `Residential Area` | `5 km` |
| `Railway Station` | `Industrial Area` | `6 km` |
| `Airport` | `Residential Area` | `9 km` |

### Sample Terminal Output — Shortest Delivery Route
```text
--- Shortest Delivery Route ---
 Route          : Warehouse -> City Center -> University -> Airport
 Total Distance : 18 km
```

---

## ⚡ Time Complexity Analysis

Let $N$ = total parcels, $V$ = number of city locations (vertices), and $E$ = number of road connections (edges).

| Operation | Underlying Structure / Algorithm | Average Time | Worst Time | Space |
| :--- | :--- | :---: | :---: | :---: |
| **Parcel Lookup / Insert / Delete** | Hash Table (Open Addressing) | $O(1)$ | $O(N)$ | $O(N)$ |
| **Enqueue / Dequeue Normal Parcel** | Circular Queue | $O(1)$ | $O(1)$ | $O(N)$ |
| **Schedule / Dispatch Urgent Parcel** | Binary Max-Heap | $O(\log N)$ | $O(\log N)$ | $O(N)$ |
| **Append / Remove History Record** | Linked List | $O(1)$ / $O(N)$ | $O(N)$ | $O(N)$ |
| **Undo Last Status Change** | Custom Stack | $O(1)$ | $O(1)$ | $O(N)$ |
| **Ordered Search (Unbalanced)** | Binary Search Tree (BST) | $O(\log N)$ | $O(N)$ | $O(N)$ |
| **Ordered Search (Balanced)** | Self-Balancing AVL Tree | $O(\log N)$ | $O(\log N)$ | $O(N)$ |
| **Network Traversal & Reachability** | BFS / DFS (Adjacency List) | $O(V + E)$ | $O(V + E)$ | $O(V)$ |
| **Shortest Delivery Route** | Dijkstra's Algorithm | $O(V^2)$ | $O(V^2)$ | $O(V)$ |
| **Minimum-Cost Network Plan** | Prim's MST Algorithm | $O(V^2)$ | $O(V^2)$ | $O(V^2)$ |

---

## 📸 Screenshots

> **Note:** Save your terminal screenshots inside the `screenshots/` directory using the exact filenames below so they render automatically on GitHub.

| Feature | Preview |
| :--- | :--- |
| **Main Menu & Parcel Registration** | ![Main Menu](screenshots/01_main_menu.png) |
| **Priority Dispatch & Undo Stack** | ![Dispatch & Undo](screenshots/02_dispatch_undo.png) |
| **BST vs. AVL Height Comparison** | ![BST vs AVL](screenshots/03_bst_avl_comparison.png) |
| **BFS & DFS Network Traversal** | ![BFS & DFS](screenshots/04_bfs_dfs_traversal.png) |
| **Dijkstra's Shortest Delivery Route** | ![Shortest Route](screenshots/05_shortest_route.png) |
| **Prim's MST Network Optimization** | ![Prim MST](screenshots/06_mst_optimization.png) |

---

## 👥 Contributors

* **CL2001 — Data Structures Lab Semester Project**
* National University of Computer and Emerging Sciences (FAST-NUCES)