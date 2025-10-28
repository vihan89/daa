#include <iostream>
#include <climits>
#include <chrono>
using namespace std;
using namespace chrono;

struct Edge {
    int src, dest, weight;
};

void printSolution(int dist[], int n, int parent[]) {
    cout << "\nVertex\tDistance from Source\tPath\n";
    cout << "------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << i << "\t";
        if (dist[i] == INT_MAX)
            cout << "INF\t\t\t";
        else
            cout << dist[i] << "\t\t\t";
        
        // Print path
        if (dist[i] != INT_MAX) {
            int curr = i;
            cout << curr;
            while (parent[curr] != -1) {
                cout << " <- " << parent[curr];
                curr = parent[curr];
            }
        }
        cout << endl;
    }
}

bool bellmanFord(Edge edges[], int V, int E, int src) {
    int dist[V];
    int parent[V];
    
    // Initialize distances
    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }
    dist[src] = 0;
    
    cout << "Bellman-Ford Algorithm\n";
    cout << "======================\n";
    cout << "Number of Vertices: " << V << endl;
    cout << "Number of Edges: " << E << endl;
    cout << "Source Vertex: " << src << endl;
    
    cout << "\nEdges:\n";
    cout << "Src\tDest\tWeight\n";
    cout << "------------------------\n";
    for (int i = 0; i < E; i++) {
        cout << edges[i].src << "\t" << edges[i].dest << "\t" 
             << edges[i].weight << endl;
    }
    
    auto start = high_resolution_clock::now();
    
    // Relax edges V-1 times
    cout << "\nRelaxation Process:\n";
    for (int i = 1; i <= V - 1; i++) {
        cout << "\nIteration " << i << ":\n";
        bool updated = false;
        
        for (int j = 0; j < E; j++) {
            int u = edges[j].src;
            int v = edges[j].dest;
            int weight = edges[j].weight;
            
            if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                cout << "  Edge (" << u << "->" << v << "): Updated dist[" 
                     << v << "] = " << dist[v] << endl;
                updated = true;
            }
        }
        
        if (!updated) {
            cout << "  No updates. Early termination.\n";
            break;
        }
    }
    
    // Check for negative-weight cycles
    cout << "\nChecking for negative cycles...\n";
    for (int i = 0; i < E; i++) {
        int u = edges[i].src;
        int v = edges[i].dest;
        int weight = edges[i].weight;
        
        if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
            cout << "Negative weight cycle detected!\n";
            return false;
        }
    }
    cout << "No negative cycles found.\n";
    
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);
    
    printSolution(dist, V, parent);
    
    cout << "\n======================\n";
    cout << "Time Complexity: O(V*E) = O(" << V << "*" << E << ") = O(" 
         << V * E << ")\n";
    cout << "Actual execution time: " << duration.count() << " microseconds\n";
    
    return true;
}

int main() {
    // Example graph
    int V = 5; // Number of vertices
    int E = 8; // Number of edges
    
    Edge edges[] = {
        {0, 1, -1}, {0, 2, 4},
        {1, 2, 3}, {1, 3, 2}, {1, 4, 2},
        {3, 2, 5}, {3, 1, 1},
        {4, 3, -3}
    };
    
    int source = 0;
    bellmanFord(edges, V, E, source);
    
    return 0;
}
