# Routing Tool for Ocean Shipping and Urban Deliveries

This project is a part of the Design of Algorithms course (DA) in Spring 2024.

## Introduction

This project aims to design efficient algorithms to solve the Travelling Salesperson Problem (TSP) in the contexts of ocean shipping and urban deliveries. The project consists of developing both an exhaustive approach and several heuristic algorithms to find optimal or near-optimal routes, emphasizing the trade-offs between optimality and efficiency.

## Problem Statement

The TSP is a well-known NP-hard problem where the goal is to find the shortest possible route that visits a set of nodes exactly once and returns to the starting node. Given the intractability of TSP, this project focuses on developing heuristic solutions that provide good approximations in a reasonable time frame. The project involves:

1. Implementing a backtracking algorithm to find the optimal solution for small graphs.
2. Developing a triangular approximation heuristic with a guaranteed approximation bound for certain graph classes.
3. Creating additional heuristics to solve TSP efficiently on large graphs.
4. Addressing TSP in real-world scenarios with graphs that are not fully connected.

## Running
To run the Routing Tool, please follow these steps:
```bash
mkdir build
cd build
cmake ..
make
./DA2324_PRJ"_G184
```

## Usage

The tool provides the following functionalities:

### Loading and Parsing Datasets:
- Load dataset files containing graphs for urban deliveries and ocean shipping.
- Parse the files to extract nodes and edges, creating appropriate graph representations.

### Backtracking Algorithm:
- Implement a backtracking algorithm to find the optimal TSP solution for small graphs.
- Evaluate the feasibility and execution time for larger graphs using this approach.

### Triangular Approximation Heuristic:
- Implement a 2-approximation algorithm for TSP based on the triangular inequality.
- Compare the performance and optimality of this heuristic against the backtracking algorithm.

### Custom Heuristics:
- Develop and implement additional heuristics to solve TSP efficiently for larger graphs.
- Compare the quality and runtime performance of these heuristics against the triangular approximation algorithm.

### TSP in Real-World Graphs:
- Develop an algorithm to solve TSP for real-world graphs that are not fully connected.
- Handle cases where a complete tour is not possible and strive for near-optimal solutions when feasible.

#### Authors
Amanda Tartarotti<br/>
Marcel Medeiros<br/>
Pedro Castro<br/>
