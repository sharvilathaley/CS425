#include <iostream>
#include <vector>
#include <limits>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

const int INF = 9999;

// Helper function to print the DVR routing table for a given node
void printDVRTable(int node, const vector<vector<int>> &table, const vector<vector<int>> &nextHop) {
    cout << "Node " << node << " Routing Table:\n";
    cout << "Dest\tCost\tNext Hop\n";
    for (int i = 0; i < table[node].size(); ++i) {
        cout << i << "\t" << table[node][i] << "\t";
        if (nextHop[node][i] == -1)
            cout << "-";
        else
            cout << nextHop[node][i];
        cout << endl;
    }
    cout << endl;
}

void simulateDVR(const vector<vector<int>> &graph) {
    int n = graph.size();
    // Initial distance matrix using direct link costs
    vector<vector<int>> dist = graph;
    // Initialize nextHop for each node:
    // If there's a direct link (i != j), nextHop[i][j] = j.
    vector<vector<int>> nextHop(n, vector<int>(n, -1));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i == j)
                nextHop[i][j] = -1;
            else if (graph[i][j] < INF)
                nextHop[i][j] = j;
            else
                nextHop[i][j] = -1;
        }
    }

    bool updated = true;
    int iteration = 0;
    
    // Print the initial state.
    cout << "--- Distance Vector Routing Simulation ---\n";
    for (int i = 0; i < n; ++i)
        printDVRTable(i, dist, nextHop);
    
    // Use synchronous rounds to update tables until no further updates.
    while (updated) {
        updated = false;
        iteration++;
        vector<vector<int>> newDist = dist;
        vector<vector<int>> newNextHop = nextHop;
        
        // For every node i, try to relax using the neighbor j's cost vector.
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                // Only consider neighbor j if there is a direct link from i.
                if (graph[i][j] >= INF)
                    continue;
                for (int k = 0; k < n; ++k) {
                    // If going from i -> j then j -> k produces a shorter route, update.
                    if (newDist[i][k] > graph[i][j] + dist[j][k]) {
                        newDist[i][k] = graph[i][j] + dist[j][k];
                        // Next hop from i to k becomes the first hop on route from i to j.
                        newNextHop[i][k] = nextHop[i][j];
                        updated = true;
                    }
                }
            }
        }
        // Update the current state with the new values.
        dist = newDist;
        nextHop = newNextHop;
        
        // Print the DVR tables for this iteration if any changes occurred.
        cout << "--- DVR Iteration " << iteration << " ---\n";
        for (int i = 0; i < n; ++i)
            printDVRTable(i, dist, nextHop);
    }
}

void simulateLSR(const vector<vector<int>> &graph) {
    int n = graph.size();
    cout << "--- Link State Routing Simulation ---\n";
    
    // For each node, run Dijkstra's algorithm and then print its routing table.
    for (int src = 0; src < n; ++src) {
        vector<int> dist(n, INF);
        vector<int> prev(n, -1);
        vector<bool> visited(n, false);
        dist[src] = 0;
        
        // Standard O(n^2) Dijkstra Implementation.
        for (int i = 0; i < n; ++i) {
            int u = -1, minDist = INF;
            for (int v = 0; v < n; ++v) {
                if (!visited[v] && dist[v] < minDist) {
                    minDist = dist[v];
                    u = v;
                }
            }
            if (u == -1)
                break;
            visited[u] = true;
            for (int v = 0; v < n; ++v) {
                if (!visited[v] && graph[u][v] < INF && dist[u] + graph[u][v] < dist[v]) {
                    dist[v] = dist[u] + graph[u][v];
                    prev[v] = u;
                }
            }
        }
        
        // Print the routing table for current node (src)
        cout << "Node " << src << " Routing Table:\n";
        cout << "Dest\tCost\tNext Hop\n";
        for (int i = 0; i < n; ++i) {
            if(i == src)
                continue;
            int hop = i;
            while(prev[hop] != src && prev[hop] != -1)
                hop = prev[hop];
            int nextHop = (prev[hop] == -1 ? -1 : hop);
            cout << i << "\t" << dist[i] << "\t" << nextHop << endl;
        }
        cout << endl;
    }
}

vector<vector<int>> readGraphFromFile(const string &filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        exit(1);
    }
    
    int n;
    file >> n;
    vector<vector<int>> graph(n, vector<int>(n));
    
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            file >> graph[i][j];
    
    file.close();
    return graph;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }
    
    string filename = argv[1];
    vector<vector<int>> graph = readGraphFromFile(filename);
    
    // Simulate Distance Vector Routing
    simulateDVR(graph);
    
    // Simulate Link State Routing
    simulateLSR(graph);
    
    return 0;
}