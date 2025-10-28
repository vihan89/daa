#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using namespace chrono;

int solutionCount = 0;
int totalNodes = 0;

void printSubset(vector<int>& subset) {
    solutionCount++;
    cout << "Solution " << solutionCount << ": { ";
    for (int i = 0; i < subset.size(); i++) {
        cout << subset[i];
        if (i < subset.size() - 1) cout << ", ";
    }
    cout << " }\n";
}

void subsetSum(int weights[], int n, int targetSum, int index, 
               int currentSum, vector<int>& subset, int remainingSum) {
    totalNodes++;
    
    // If current sum equals target, print solution
    if (currentSum == targetSum) {
        printSubset(subset);
        return;
    }
    
    // If we've processed all elements or sum exceeded, return
    if (index >= n || currentSum > targetSum)
        return;
    
    // Pruning: if current sum + remaining sum < target, no solution possible
    if (currentSum + remainingSum < targetSum)
        return;
    
    // Include current element
    subset.push_back(weights[index]);
    subsetSum(weights, n, targetSum, index + 1, 
              currentSum + weights[index], subset, 
              remainingSum - weights[index]);
    subset.pop_back(); // Backtrack
    
    // Exclude current element
    subsetSum(weights, n, targetSum, index + 1, currentSum, subset, 
              remainingSum - weights[index]);
}

void solveSubsetSum(int weights[], int n, int targetSum) {
    cout << "\nSum of Subset Problem using Backtracking\n";
    cout << "=========================================\n";
    cout << "Target Sum (M): " << targetSum << endl;
    cout << "Weights: { ";
    
    int totalWeight = 0;
    for (int i = 0; i < n; i++) {
        cout << weights[i];
        if (i < n - 1) cout << ", ";
        totalWeight += weights[i];
    }
    cout << " }\n";
    cout << "Total weight: " << totalWeight << endl;
    
    if (totalWeight < targetSum) {
        cout << "\nNo solution possible (total weight < target sum)\n";
        return;
    }
    
    solutionCount = 0;
    totalNodes = 0;
    vector<int> subset;
    
    auto start = high_resolution_clock::now();
    
    cout << "\nFinding all subsets that sum to " << targetSum << ":\n";
    cout << "-----------------------------------------\n";
    
    subsetSum(weights, n, targetSum, 0, 0, subset, totalWeight);
    
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);
    
    cout << "\n=========================================\n";
    if (solutionCount == 0) {
        cout << "No solution found!\n";
    } else {
        cout << "Total solutions found: " << solutionCount << endl;
    }
    cout << "Total nodes explored: " << totalNodes << endl;
    cout << "Execution time: " << duration.count() << " microseconds\n";
}

int main() {
    int M = 35;
    
    // Test case 1
    cout << "\n========== TEST CASE 1 ==========\n";
    int w1[] = {5, 7, 10, 12, 15, 18, 20};
    int n1 = 7;
    solveSubsetSum(w1, n1, M);
    
    // Test case 2
    cout << "\n\n========== TEST CASE 2 ==========\n";
    int w2[] = {20, 18, 15, 12, 10, 7, 5};
    int n2 = 7;
    solveSubsetSum(w2, n2, M);
    
    // Test case 3
    cout << "\n\n========== TEST CASE 3 ==========\n";
    int w3[] = {15, 7, 20, 5, 18, 10, 12};
    int n3 = 7;
    solveSubsetSum(w3, n3, M);
    
    cout << "\n\n=== COMPARISON ===\n";
    cout << "All three test cases have the same elements but in different orders.\n";
    cout << "The order affects the search tree traversal and pruning efficiency.\n";
    cout << "- Sorted ascending (test 1): Best for finding small sum combinations\n";
    cout << "- Sorted descending (test 2): Better pruning, often faster\n";
    cout << "- Random order (test 3): Performance varies\n";
    
    return 0;
}
