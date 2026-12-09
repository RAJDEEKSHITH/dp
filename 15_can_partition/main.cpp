#include <bits/stdc++.h>

using namespace std;

// Space optimization
// Time Complexity: O(N * K)
// Space Complexity: O(K)

bool subsetSumToKOPT(int n, int k, vector<int>& arr) {
    vector<bool> prev(k + 1, false), curr(k + 1, false);
    prev[0] = curr[0] = true;
    
    if (arr[0] <= k) {
        prev[arr[0]] = true;
    }
    
    for (int idx = 1; idx < n; idx++) {
        for (int target = 1; target <= k; target++) {
            bool notTake = prev[target];
            bool take = false;
            if (arr[idx] <= target) {
                take = prev[target - arr[idx]];
            }
            curr[target] = take || notTake;
        }
        prev = curr;
    }
    return prev[k];
}

bool canPartition(vector<int>& arr, int k) {
    int n = arr.size();
    int sum = 0;
    for(int i = 0; i < n; i++) {
        sum += arr[i];
    }
    if(sum % 2 == 1) return false;
    int target = sum / 2;
    return subsetSumToKOPT(n, target, arr);
}

int main() {
    vector<int> arr = {2,3,3,3,4,5};
    cout<<canPartition(arr,10);
    return 0;
}