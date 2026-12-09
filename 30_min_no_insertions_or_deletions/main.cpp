#include <bits/stdc++.h>

using namespace std;
// Minimum insertions/Deletions to convert string A to string B
int lcsOpt(const string& s1, const string& s2) {
    int n = s1.size(), m = s2.size();
    vector<int> prev(m + 1, 0), curr(m + 1, 0);

    for (int i = 1; i <= n; i++) {         // Fixed: loop up to n
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                curr[j] = 1 + prev[j - 1];
            } else {
                curr[j] = max(prev[j], curr[j - 1]);
            }
        }
        prev = curr;
    }
    return prev[m];
}

int minInsertionsDeletions(string& s1, string& s2) {
    int lenOfLCS = lcsOpt(s1, s2);
    int insertions = s2.size() - lenOfLCS;
    int deletions = s1.size() - lenOfLCS;
    return insertions + deletions;
    
}

int main() {
    string s1 = "abcdx";
    string s2 = "xyz";
    cout<<minInsertionsDeletions(s1, s2)<<"\n";
    return 0;
}