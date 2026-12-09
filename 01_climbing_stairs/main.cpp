#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <set>
#include <map>

using namespace std;

/*

dp pattens questions :-
-> count the total no of ways.
-> multiple ways to find the minimum, maximum
-> try all possible ways

*/
int climbStairs(int n) {
    if(n == 1)return 1;
    if(n == 2) return 2;
    int left = climbStairs(n-1);
    int right = climbStairs(n-2);
    return left + right;
}
int main() {
    cout<<climbStairs(4);
    return 0;
}