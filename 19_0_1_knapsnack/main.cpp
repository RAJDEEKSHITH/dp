#include <bits/stdc++.h>

using namespace std;

int solveRec(int idx, int capacity, vector<int>& weights, vector<int>& values) {
    if(idx == 0) {
        if(weights[idx] == capacity) {
            return values[0];
        } else {
            return 0;
        }
    }
    int pick = INT_MIN;
    if(weights[idx] <= capacity) {
        pick = values[idx] + solveRec(idx - 1, capacity - weights[idx], weights, values);
    }
    int notPick = solveRec(idx - 1, capacity, weights, values);
    return max(pick, notPick);
}

int knapsackRec(vector<int>& weights, vector<int>& values, int capacity) {
        // No item leaves only the empty selection.
        if (weights.empty()) {
            return 0;
        }
 
        int n = weights.size();
 
        // The final index exposes every item.
        return solveRec(n - 1, capacity, weights, values);
}

int main() {
    vector<int> weights = {1, 2, 4, 5};
    vector<int> values = {5, 4, 8, 6};
    int capacity = 5;
    cout<<knapsackRec(weights, values, capacity)<<"\n";
    return 0;
}