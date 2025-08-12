# CS425 Assignment 3: Routing Protocols Simulation

## Team Members
- **Samyak Singhania (210917)**
- **Sanath Salampuria (210919)**
- **Sharvil Sachin Athaley (210961)**

## Objective
To simulate two fundamental routing protocols — **Distance Vector Routing (DVR)** and **Link State Routing (LSR)** — based on an input network topology, and generate routing tables using each protocol's logic.

## Setup Instructions

1. **Compile the Simulation Code:**
   ```bash
   make
   ```

2. **Run the Simulation:**
   ```bash
   ./routing_simulation <input_file>
   ```

> ⚠️ Note: Ensure the input file is formatted correctly as described below.

## Input File Format
- First line: An integer `n`, the number of nodes in the network.
- Next `n` lines: Each line has `n` integers representing the cost from node `i` to node `j`.
- Use a large constant (e.g., 9999) to indicate no direct link.

### Example Input
```
4
0 10 100 30
10 0 20 40
100 20 0 10
30 40 10 0
```

## Implemented Features

- **Distance Vector Routing (DVR)**
  - Simulates the Bellman-Ford algorithm in a synchronous, iterative manner.
  - Routing tables are updated until convergence.
  - Outputs tables after each iteration.

- **Link State Routing (LSR)**
  - Uses Dijkstra’s algorithm per node to compute shortest paths.
  - Outputs routing table of each node once computation completes.

- **Routing Table Format**
  - **Dest**: Destination node
  - **Cost**: Minimum cost to reach the destination
  - **Next Hop**: Immediate next node on the shortest path

## Code Flow

1. **Parse Input and Build Graph**
   - Read adjacency matrix from input file.

2. **Distance Vector Routing**
   - Initialize routing tables using direct link costs.
   - Perform iterative updates using the Bellman-Ford logic until no further updates.

3. **Link State Routing**
   - For each node, run Dijkstra’s algorithm.
   - Record shortest distances and paths to generate routing tables.

## Sample Output
```
--- Distance Vector Routing Simulation ---
Node 0 Routing Table:
Dest    Cost    Next Hop
0       0       -
1       10      1
2       30      1
3       30      3

... (other nodes and iterations)

--- Link State Routing Simulation ---
Node 0 Routing Table:
Dest    Cost    Next Hop
1       10      1
2       30      1
3       30      3

... (other nodes)
```

## Dependencies
- C++ compiler (e.g., g++)
- Compatible with any standard Linux or Unix environment

## Contributions of Team Members
Each team member contributed equally (33.33%) to the project:

- **Samyak Singhania:** Implemented DVR algorithm and iteration logic.
- **Sanath Salampuria:** Implemented LSR using Dijkstra’s algorithm.
- **Sharvil Sachin Athaley:** Handled input parsing, code integration, and README documentation.

## Testing
- Verified DVR convergence on different topologies.
- Validated correctness of LSR paths using small and large networks.
- Compared output against manual calculations for accuracy.

## References
- Computer Networking: A Top-Down Approach, Jim Kurose
- Lecture slides and class discussions

## Academic Integrity Declaration
We, the undersigned, declare that we have completed this assignment **independently** and have not engaged in any form of plagiarism. All code and documentation are our own work, and external references have been appropriately cited.

