#include <bits/stdc++.h>

using namespace std;

void printLcs(string& s1, string& s2, int n, int m) {
    vector<vector<int>> dp(n + 1, vector<int> (m + 1, -1));

    for(int i = 0; i <= n; i++) dp[i][0] = 0;
    for(int j = 0; j <= m; j++) dp[0][j] = 0;

    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= m; j++) {
             if(s1[i - 1] == s2[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            } else {
                int skip1 = dp[i - 1][j];
                int skip2 = dp[i][j - 1];
                dp[i][j] = max(skip1,skip2);
            }
        }
    }
    int len = dp[n][m];
    string ans = "";
    int idx = len - 1;
    for(int i = 0; i < len; i++) ans += "$";
    int i = n, j = m;
    while(i > 0 && j > 0) {
        if(s1[i-1] == s2[j - 1]) {
            ans[idx] = s1[i - 1];
            idx--;
            i--;
            j--;
        } else if(dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    cout<<ans<<"\n";
}

int main() {
    string s1 = "acded";
    string s2 = "ced";
    printLcs(s1, s2, s1.size(), s2.size());
    return 0;
}