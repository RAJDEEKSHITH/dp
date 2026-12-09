#include <bits/stdc++.h>


int f(int day, std::vector<std::vector<int>>& matrix, int last_task) {
    if(day == 0) {
        int maxi = INT_MIN;
        for(int task = 0; task < 3; task++) {
            if(task != last_task) {
                maxi = std::max(maxi,matrix[0][task]);
            }
        }
        return maxi;
    }
    int max_points = INT_MIN;
    for(int task = 0; task < 3; task++) {
        if(task != last_task) {
            int points = matrix[day][task] + f(day-1,matrix,task);
            max_points = std::max(points, max_points);
        }
    }
    return max_points;
}

int ninjaTraining(std::vector<std::vector<int>>& matrix) {
    int n = matrix.size();
    return f(n-1, matrix, 3);
}

int fMemo(int day, std::vector<std::vector<int>>& matrix, int last_task, std::vector<std::vector<int>>& dp) {
    if(day == 0) {
        int maxi = INT_MIN;
        for(int task = 0; task < 3; task++) {
            if(task != last_task) {
                maxi = std::max(maxi,matrix[day][task]);
            }
        }
        return maxi;
    }
    if(dp[day][last_task] != -1) return dp[day][last_task];
    int max_points = INT_MIN;
    for(int task = 0; task < 3; task++) {
        if(task != last_task) {
            int points = matrix[day][task] + fMemo(day-1,matrix, task, dp);
            max_points = std::max(points, max_points);
        }
    }
    return dp[day][last_task] = max_points;
}

int ninjaTrainingMemo(std::vector<std::vector<int>>& matrix,std::vector<std::vector<int>>& dp) {
    int n = matrix.size();
    return fMemo(n-1, matrix, 3, dp);
}


int ninjaTrainingTab(std::vector<std::vector<int>>& matrix) {
    int n = matrix.size();
    std::vector<std::vector<int>> dp(n, std::vector<int>(4, 0));

    // Base case (day 0): best score for each possible task on day 1
    dp[0][0] = std::max(matrix[0][1], matrix[0][2]);
    dp[0][1] = std::max(matrix[0][0], matrix[0][2]);
    dp[0][2] = std::max(matrix[0][0], matrix[0][1]);
    dp[0][3] = std::max({matrix[0][0], matrix[0][1], matrix[0][2]});

    for (int day = 1; day < n; day++) {
        for (int next_task = 0; next_task < 4; next_task++) {
            int max_points = INT_MIN;
            for (int task = 0; task < 3; task++) {
                if (task != next_task) {
                    int points = matrix[day][task] + dp[day - 1][task];
                    max_points = std::max(max_points, points);
                }
            }
            dp[day][next_task] = max_points;
        }
    }

    // On the final day (n - 1), there is no day n, so next_task = 3 (no restriction)
    return dp[n - 1][3];
}

int main() {
    std::vector<std::vector<int>> matrix = {{10, 40, 70}, {20, 50, 80}, {30, 60, 90}};
    std::vector<std::vector<int>> dp(matrix.size(), std::vector<int>(4,-1));
    std::cout<<ninjaTraining(matrix)<<"\n";
    std::cout<<ninjaTrainingMemo(matrix, dp)<<"\n";
    return 0;
}