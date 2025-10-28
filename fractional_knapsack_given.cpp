#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Item {
    int weight;
    int profit;
    double ratio;
    int id;
};

bool compare(Item a, Item b) {
    return a.ratio > b.ratio;
}

double fractionalKnapsack(Item items[], int n, int capacity) {
    // Sort items by profit/weight ratio in descending order
    sort(items, items + n, compare);
    
    double totalProfit = 0.0;
    int remainingCapacity = capacity;
    
    cout << "\nItems selected:\n";
    cout << "Item\tWeight\tProfit\tRatio\tFraction\tProfit Gained\n";
    cout << "------------------------------------------------------------\n";
    
    for (int i = 0; i < n; i++) {
        if (remainingCapacity == 0) break;
        
        if (items[i].weight <= remainingCapacity) {
            // Take the whole item
            totalProfit += items[i].profit;
            remainingCapacity -= items[i].weight;
            cout << "I" << items[i].id << "\t" << items[i].weight << "\t" 
                 << items[i].profit << "\t" << fixed << setprecision(2) 
                 << items[i].ratio << "\t1.00\t\t" << items[i].profit << endl;
        } else {
            // Take fraction of the item
            double fraction = (double)remainingCapacity / items[i].weight;
            double profitGained = items[i].profit * fraction;
            totalProfit += profitGained;
            cout << "I" << items[i].id << "\t" << items[i].weight << "\t" 
                 << items[i].profit << "\t" << fixed << setprecision(2) 
                 << items[i].ratio << "\t" << fraction << "\t\t" 
                 << profitGained << endl;
            remainingCapacity = 0;
        }
    }
    
    return totalProfit;
}

int main() {
    // Given: Items I=(I1,I2,I3,I4,I5)
    // Weight w=(5,10,20,30,40)
    // Profit p=(30,20,100,90,160)
    // Capacity W=60
    
    int n = 5;
    int capacity = 60;
    Item items[5];
    
    int weights[] = {5, 10, 20, 30, 40};
    int profits[] = {30, 20, 100, 90, 160};
    
    cout << "Fractional Knapsack Problem\n";
    cout << "============================\n";
    cout << "Knapsack Capacity: " << capacity << endl;
    cout << "\nInitial Items:\n";
    cout << "Item\tWeight\tProfit\tProfit/Weight Ratio\n";
    cout << "--------------------------------------------\n";
    
    for (int i = 0; i < n; i++) {
        items[i].id = i + 1;
        items[i].weight = weights[i];
        items[i].profit = profits[i];
        items[i].ratio = (double)profits[i] / weights[i];
        
        cout << "I" << items[i].id << "\t" << items[i].weight << "\t" 
             << items[i].profit << "\t" << fixed << setprecision(2) 
             << items[i].ratio << endl;
    }
    
    double maxProfit = fractionalKnapsack(items, n, capacity);
    
    cout << "\n============================\n";
    cout << "Maximum Profit: " << fixed << setprecision(2) << maxProfit << endl;
    
    return 0;
}
