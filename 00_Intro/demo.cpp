#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Helper function to add two huge numbers stored as strings
string addStrings(string num1, string num2) {
    string result = "";
    int i = num1.size() - 1;
    int j = num2.size() - 1;
    int carry = 0;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += num1[i--] - '0';
        if (j >= 0) sum += num2[j--] - '0';
        
        result.push_back((sum % 10) + '0');
        carry = sum / 10;
    }
    reverse(result.begin(), result.end());
    return result;
}

string fibExact(int n) {
    if (n == 0) return "0";
    if (n == 1) return "1";

    vector<string> dp(n + 1);
    dp[0] = "0";
    dp[1] = "1";

    for (int i = 2; i <= n; i++) {
        dp[i] = addStrings(dp[i - 1], dp[i - 2]);
    }
    return dp[n];
}

int main() {
    int n = 700;
    cout << fibExact(n) << endl;
    return 0;
}
