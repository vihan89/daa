#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

#define N 4
#define INF INT_MAX

int costMatrix[N][N];
int finalPath[N + 1];
int finalCost = INF;
bool visited[N];
int nodesExplored = 0;

void printMatrix() {
    cout << "\nCost Matrix:\n";
    cout << "   ";
    for (int i = 0; i < N; i++) {
        cout << (char)('A' + i) << "  ";
    }
    cout << endl;
    
    for (int i = 0; i < N; i++) {
        cout << (char)('A' + i) << "  ";
        for (int j = 0; j < N; j++) {
            if (costMatrix[i][j] == INF)
                cout << "∞  ";
            else
                cout << costMatrix[i][j] << "  ";
        }
        cout << endl;
    }
}

void printPath(vector<int>& path, int cost) {
    cout << "Path: ";
    for (int i = 0; i < path.size(); i++) {
        cout << (char)('A' + path[i]);
        if (i < path.size() - 1) cout << " -> ";
    }
    cout << "\nCost: " << cost << endl;
}

int calculateLowerBound(vector<int>& path, int currentCost) {
    int bound = currentCost;
    
    // For unvisited cities, add minimum outgoing edge
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            int minEdge = INF;
            for (int j = 0; j < N; j++) {
                if (i != j && costMatrix[i][j] < minEdge) {
                    minEdge = costMatrix[i][j];
                }
            }
            if (minEdge != INF)
                bound += minEdge;
        }
    }
    
    return bound;
}

void tspBranchAndBound(vector<int>& path, int currentCost, int level) {
    nodesExplored++;
    
    // If all cities visited
    if (level == N) {
        // Add cost to return to starting city
        int lastCity = path[level - 1];
        int firstCity = path[0];
        
        if (costMatrix[lastCity][firstCity] != INF) {
            int totalCost = currentCost + costMatrix[lastCity][firstCity];
            
            if (totalCost < finalCost) {
                finalCost = totalCost;
                for (int i = 0; i < N; i++) {
                    finalPath[i] = path[i];
                }
                finalPath[N] = path[0]; // Complete the cycle
                
                cout << "\nNew best solution found!\n";
                printPath(path, totalCost);
            }
        }
        return;
    }
    
    // Try all unvisited cities
    for (int i = 0; i < N; i++) {
        if (!visited[i] && costMatrix[path[level - 1]][i] != INF) {
            int newCost = currentCost + costMatrix[path[level - 1]][i];
            
            // Calculate lower bound
            visited[i] = true;
            path.push_back(i);
            int lowerBound = calculateLowerBound(path, newCost);
            
            // Prune if lower bound exceeds current best
            if (lowerBound < finalCost) {
                tspBranchAndBound(path, newCost, level + 1);
            }
            
            // Backtrack
            path.pop_back();
            visited[i] = false;
        }
    }
}

int main() {
    // Initialize cost matrix from problem statement
    int cost[N][N] = {
        {0, 4, 2, 1},
        {4, 0, 13, 9},
        {2, 13, 0, 8},
        {1, 9, 8, 0}
    };
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            costMatrix[i][j] = cost[i][j];
        }
    }
    
    cout << "Travelling Salesman Problem using LC Branch and Bound\n";
    cout << "======================================================\n";
    
    printMatrix();
    
    cout << "\nStarting TSP from city A...\n";
    cout << "----------------------------\n";
    
    // Initialize
    for (int i = 0; i < N; i++) {
        visited[i] = false;
    }
    
    vector<int> path;
    path.push_back(0); // Start from city A (index 0)
    visited[0] = true;
    
    tspBranchAndBound(path, 0, 1);
    
    cout << "\n======================================================\n";
    cout << "FINAL SOLUTION:\n";
    cout << "Optimal Path: ";
    for (int i = 0; i <= N; i++) {
        cout << (char)('A' + finalPath[i]);
        if (i < N) cout << " -> ";
    }
    cout << "\nMinimum Cost: " << finalCost << endl;
    cout << "Total nodes explored: " << nodesExplored << endl;
    
    cout << "\nPath breakdown:\n";
    for (int i = 0; i < N; i++) {
        char from = (char)('A' + finalPath[i]);
        char to = (char)('A' + finalPath[i + 1]);
        cout << from << " -> " << to << " : " 
             << costMatrix[finalPath[i]][finalPath[i + 1]] << endl;
    }
    
    return 0;
}
