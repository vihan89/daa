#include <iostream>
#include <iomanip>
using namespace std;

void print01Knapsack(int n, int capacity, int weights[], int profits[]) {
    // Create DP table
    int dp[n + 1][capacity + 1];
    
    cout << "\n0/1 Knapsack Problem using Dynamic Programming\n";
    cout << "===============================================\n";
    cout << "Number of objects: " << n << endl;
    cout << "Knapsack Capacity: " << capacity << endl;
    
    cout << "\nItems:\n";
    cout << "Item\tWeight\tProfit\n";
    cout << "------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << (i + 1) << "\t" << weights[i] << "\t" << profits[i] << endl;
    }
    
    // Build DP table
    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= capacity; w++) {
            if (i == 0 || w == 0) {
                dp[i][w] = 0;
            } else if (weights[i - 1] <= w) {
                dp[i][w] = max(profits[i - 1] + dp[i - 1][w - weights[i - 1]], 
                              dp[i - 1][w]);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }
    
    // Print DP table
    cout << "\nDP Table:\n";
    cout << "W\\I\t";
    for (int i = 0; i <= n; i++) {
        cout << i << "\t";
    }
    cout << endl;
    cout << "------------------------------------------------\n";
    
    for (int w = 0; w <= capacity; w++) {
        cout << w << "\t";
        for (int i = 0; i <= n; i++) {
            cout << dp[i][w] << "\t";
        }
        cout << endl;
    }
    
    // Backtrack to find selected items
    cout << "\nItems selected:\n";
    int res = dp[n][capacity];
    int w = capacity;
    
    for (int i = n; i > 0 && res > 0; i--) {
        if (res != dp[i - 1][w]) {
            cout << "Item " << i << " (Weight: " << weights[i - 1] 
                 << ", Profit: " << profits[i - 1] << ")\n";
            res -= profits[i - 1];
            w -= weights[i - 1];
        }
    }
    
    cout << "\n===============================================\n";
    cout << "Maximum Profit: " << dp[n][capacity] << endl;
}

int main() {
    // Problem: n=4, Capacity M=5
    // Weights (W1,W2,W3,W4) = (2,3,4,5)
    // Profits (P1,P2,P3,P4) = (3,4,5,6)
    
    int n = 4;
    int capacity = 5;
    int weights[] = {2, 3, 4, 5};
    int profits[] = {3, 4, 5, 6};
    
    print01Knapsack(n, capacity, weights, profits);
    
    return 0;
}
