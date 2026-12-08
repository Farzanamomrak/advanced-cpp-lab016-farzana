# Advanced Graph Algorithms Lab

## Core Concepts

This lab focuses on directed graphs, graph traversal methods, shortest-path algorithms, and strongly connected components (SCCs). A directed graph consists of vertices connected by edges that have a specific direction. Unlike an undirected graph, an edge from vertex A to vertex B does not automatically mean that an edge exists from B to A. The graph is represented using an adjacency map, where each vertex stores its neighboring vertices and the corresponding edge weights. This representation supports graph operations such as adding and removing vertices and edges, checking connections, and finding paths. The lab also explores BFS and DFS for graph traversal, Dijkstra's algorithm for finding shortest paths, and Kosaraju's algorithm for identifying strongly connected components.

## Required Methods

- addVertex: Adds a new vertex to the graph if it does not already exist.
- addEdge: Adds a directed, weighted edge between two vertices. If either endpoint does not exist, it is added automatically.
- removeVertex:Removes a vertex and all incoming and outgoing edges connected to it.
- removeEdge:Removes a directed edge between two vertices.
- containsVertex: Checks whether a vertex exists in the graph.
- containsEdge:Checks whether a directed edge exists between two vertices.
- neighbors: Returns the vertices directly reachable from a given vertex.
- weight: Returns the weight of an edge between two vertices.
- inDegree: Counts the number of incoming edges connected to a vertex.
- outDegree: Counts the number of outgoing edges from a vertex.
- bfs: Uses Breadth-First Search to explore reachable vertices level by level.
- dfs: Uses Depth-First Search to explore one path as deeply as possible before backtracking.
- hasPath: Determines whether a directed path exists between two vertices.
- shortestPath: Uses Dijkstra's algorithm to find a minimum-weight path between two vertices. This implementation assumes nonnegative edge weights.
- stronglyConnectedComponents: Identifies groups of vertices where every vertex can reach every other vertex in the same group.
- isStronglyConnected: Checks whether the graph consists of a single strongly connected component.

## Analysis Questions

### 1. Explain the difference between BFS and DFS.

Breadth-First Search (BFS) and Depth-First Search (DFS) are two algorithms used to traverse graphs, but they explore vertices in different ways.

BFS explores a graph level by level. It visits the starting vertex first, followed by its immediate neighbors, and then continues to vertices farther away. BFS typically uses a queue to keep track of the vertices waiting to be explored. It is useful for finding the shortest path in an unweighted graph because it discovers vertices in order of their distance from the starting point.

DFS follows one path as deeply as possible before returning to explore other paths. It uses a stack or recursion to keep track of the vertices it needs to revisit. DFS is useful for exploring graph structures, identifying connected regions, and supporting algorithms such as strongly connected component detection.

The main difference is that BFS prioritizes visiting nearby vertices first, while DFS prioritizes exploring a path deeply before backtracking.

### 2. Why is SCC detection useful in dependency graphs and social networks?

Strongly Connected Components (SCCs) are useful because they identify groups of vertices in which every vertex can reach every other vertex through directed paths.

In dependency graphs, SCC detection can identify circular dependencies. For example, if one software module depends on another module, and that second module eventually depends back on the first, they belong to the same strongly connected component. Identifying these cycles can help developers understand and manage complicated dependency structures.

In social networks, SCCs can identify groups of users who are mutually reachable through directed relationships. For example, if directed edges represent who follows whom, an SCC represents a group in which every user can reach every other user through a sequence of following relationships.

SCC detection helps reveal groups with strong mutual connectivity and makes it easier to understand the overall structure of a directed network.

### 3. How do adjacency maps improve lookup and update operations?

An adjacency map stores each vertex along with a map of its neighboring vertices and their edge weights. This makes it easier to access information about a particular vertex or edge without searching through an entire list of edges.

For example, checking whether an edge exists or retrieving its weight can be performed using the map's key lookup operations. Adding and removing edges is also straightforward because the program can directly access the corresponding vertex's neighbor map.

With an unordered map, these operations have an average time complexity of O(1) for individual lookups, insertions, and removals. In the worst case, hash collisions can make these operations slower.

Overall, adjacency maps provide an efficient way to manage directed graphs, especially when the program frequently checks connections or updates edge information.

### 4. Explain the complexity of traversal and SCC computation.

For a graph with V vertices and E edges, BFS and DFS both have a time complexity of O(V + E) when using an adjacency-list representation. Each reachable vertex is visited once, and its outgoing edges are examined during traversal.

Kosaraju's algorithm is used to find strongly connected components. It performs DFS to determine the finishing order of vertices, creates the transpose of the graph by reversing its directed edges, and performs another DFS to identify the components.

The overall time complexity of SCC detection is also O(V + E). This is because the algorithm processes the vertices and edges a constant number of times.

The adjacency-map representation allows the graph to be traversed efficiently without checking every possible pair of vertices.

### 5. How do shortest-path algorithms differ from simple reachability checks?

A reachability check determines whether a path exists between two vertices. It answers a yes-or-no question and does not need to calculate the cost or length of the path.

For example, the hasPath method uses graph traversal to determine whether a destination vertex can be reached from a starting vertex.

A shortest-path algorithm goes further by finding a path with the minimum total cost or distance. In this lab, the shortestPath method uses Dijkstra's algorithm, which considers edge weights when selecting the best path. It uses a priority queue to process vertices according to their current shortest known distances.

The important difference is that reachability only checks whether a connection exists, while shortest-path algorithms determine the most efficient route based on the edge weights. Dijkstra's algorithm requires nonnegative edge weights.

## Writing Prompt

A directed graph is more suitable than an undirected graph when relationships or connections have a specific direction. For example, in a social network, one user may follow another user without that relationship being mutual. Similarly, in a dependency graph, one software component may depend on another component, but the reverse dependency does not necessarily exist. Using a directed graph makes it possible to represent these relationships accurately.

Strongly Connected Components help reveal the structure of these networks by identifying groups of vertices that can all reach one another through directed paths. These groups represent regions of mutual connectivity within a larger directed graph. For example, SCC detection can help identify circular dependencies in software systems or groups of mutually reachable users in a social network.

Directed graphs provide a useful way to represent one-way relationships, while SCC detection helps explain how different parts of a network are connected. Together, these concepts make it easier to analyze complex systems and understand the relationships between their components.