# Striver Dynamic Programming Playlist – Selective Watch Plan

## The Dependency Chain (Why You Must Watch DP 1–8 in Order)

Watch the opening block sequentially—each problem introduces a specific coding mechanic that Striver reuses throughout the 56-video playlist.

- **DP 1 (Fibonacci):** Teaches the basic Memoization cache setup (`vector<int> dp(n+1, -1)`).

- **DP 3 & DP 4 (Frog Jump & Frog Jump with K):** Teaches how to write a recurrence from index `n-1` down to `0`, and how to use a `for` loop inside recursion when you have multiple jump choices (1 to K).

  - **Skip DP 2 (Climbing Stairs):** It is literally identical to DP 1.

- **DP 5 (House Robber / Max Non-Adjacent Sum):** The most important video in the playlist. Introduces the **Pick / Not Pick (Take / Not Take)** pattern. Every single Knapsack and Subset problem (DP 14–24) is built directly on this exact two-line template.

- **DP 6 (House Robber 2):** Takes 8 minutes; teaches how to handle circular arrays by calling DP 5 twice.

- **DP 7 (Ninja's Training):** The bridge to 2D DP. Teaches how to pass the previous choice (`last`) as a second parameter `f(day, last)`. Without this, LIS (`f(ind, prev_ind)`) and state-based Infosys problems won't click.

## Where You Can Safely Skip Without Breaking Flow

Once you finish DP 1 through DP 10 in order, you have all the core mechanics. The reason we cut 38 videos from the rest of the playlist is not to skip concepts, but to skip duplicate variations of the exact same problem.

### 1. Grids (DP 8–13)

- **Watch:**
  - DP 8
  - DP 9
  - DP 10

- **Skip:**
  - DP 11–13 (Triangle, Falling Path, 3D Cherry Pickup).

**Reason:** They use the exact same down/right movement rules you already learned in DP 8–10.

### 2. Subsequences (DP 14–24)

- **Watch:**
  - DP 14
  - DP 15
  - DP 17
  - DP 19
  - DP 20
  - DP 22

- **Skip:**
  - DP 16
  - DP 18
  - DP 21
  - DP 23
  - DP 24

**Reason:** For example, Target Sum in DP 21 is literally identical to Count Partitions with Difference in DP 18—Striver even says "copy-paste the previous code".

### 3. Strings (DP 25–34)

- **Watch:**
  - DP 25 (LCS)
  - DP 27 (LC Substring)
  - DP 33 (Edit Distance)

- **Skip:**
  - DP 26
  - DP 28–32
  - DP 34

**Reason:** Longest Palindromic Subsequence, Min Insertions, Shortest Common Supersequence are all 2-line wrappers around LCS.

### 4. Stocks & Partitions (DP 35–40 & DP 48–56)

- **Skip all videos in these ranges for this 1-week OA prep.**

**Reason:** They are standalone blocks (Stock state machines and Matrix Chain Multiplication) that do not connect to the core subsequence/grid problems.

### 5. LIS (DP 41–47)

- **Watch:**
  - DP 41 (Longest Increasing Subsequence)

- **Skip:**
  - DP 42–47 (Printing LIS, Bitonic, String Chain and other follow-up variations).

**Reason:** Watch DP 41 so you know the `(ind, prev_ind)` pattern; the six follow-up variations can be skipped.

## Bottom Line

Watch DP 1, 3, 4, 5, 6, 7, 8, 9, 10 strictly in sequence during Days 1–3 so you never miss a foundational trick, then cherry-pick the remaining core templates on Days 4–5.

---

## Final Watch Order (Video Numbers)

Watch the following videos in this exact order:

1. DP 1 – Fibonacci
2. DP 3 – Frog Jump
3. DP 4 – Frog Jump with K
4. DP 5 – House Robber / Max Non-Adjacent Sum
5. DP 6 – House Robber 2
6. DP 7 – Ninja's Training
7. DP 8
8. DP 9
9. DP 10
10. DP 14
11. DP 15
12. DP 17
13. DP 19
14. DP 20
15. DP 22
16. DP 25 – Longest Common Subsequence (LCS)
17. DP 27 – Longest Common Substring
18. DP 33 – Edit Distance
19. DP 41 – Longest Increasing Subsequence (LIS)

**Total: 19 videos**

**Skipped videos:** DP 2, DP 11–13, DP 16, DP 18, DP 21, DP 23–24, DP 26, DP 28–32, DP 34–40, DP 42–47, DP 48–56.









You are completely right—do not skip the early foundational videos. Striver structures the first 7 videos as progressive building blocks where each problem introduces a specific coding mechanic that he reuses for the rest of the 56-video playlist.

If you skip DP 3, 5, or 7, later videos will feel confusing because he assumes you already know those mechanics.

The Dependency Chain (Why You Must Watch DP 1–8 in Order)
Watch the opening block sequentially—each video unlocks a specific tool:

DP 1 (Fibonacci): Teaches the basic Memoization cache setup (vector<int> dp(n+1, -1)).

DP 3 & DP 4 (Frog Jump & Frog Jump with K): Teaches how to write a recurrence from index n-1 down to 0, and how to use a for loop inside recursion when you have multiple jump choices (1 to K). (Skip DP 2 Climbing Stairs—it is literally identical to DP 1).

DP 5 (House Robber / Max Non-Adjacent Sum): The most important video in the playlist. Introduces the "Pick / Not Pick" (Take / Not Take) pattern. Every single Knapsack and Subset problem (DP 14–24) is built directly on this exact two-line template.

DP 6 (House Robber 2): Takes 8 minutes; teaches how to handle circular arrays by calling DP 5 twice.

DP 7 (Ninja's Training): The bridge to 2D DP. Teaches how to pass the previous choice (last) as a second parameter f(day, last). Without this, LIS (f(ind, prev_ind)) and state-based Infosys problems won't click.

Where You Can Safely Skip Without Breaking Flow
Once you finish DP 1 through DP 10 in order, you have all the core mechanics. The reason we cut 38 videos from the rest of the playlist is not to skip concepts, but to skip duplicate variations of the exact same problem:

In Grids (DP 8–13): Watch DP 8, 9, 10. Skip DP 11–13 (Triangle, Falling Path, 3D Cherry Pickup)—they use the exact same down/right movement rules you already learned in DP 8–10.

In Subsequences (DP 14–24): Watch DP 14, 15, 17, 19, 20, 22. Skip DP 16, 18, 21, 23, 24 (e.g., Target Sum in DP 21 is literally identical to Count Partitions with Difference in DP 18—Striver even says "copy-paste the previous code").

In Strings (DP 25–34): Watch DP 25 (LCS), DP 27 (LC Substring), DP 33 (Edit Distance). Skip DP 26, 28–32, 34 (Longest Palindromic Subsequence, Min Insertions, Shortest Common Supersequence are all 2-line wrappers around LCS).

In Stocks & Partitions (DP 35–40 & DP 48–56): Skip all of them for this 1-week OA prep. They are standalone blocks (Stock state machines and Matrix Chain Multiplication) that do not connect to the core subsequence/grid problems.

In LIS (DP 41–47): Watch DP 41 (Longest Increasing Subsequence) so you know the (ind, prev_ind) pattern; skip the 6 follow-up variations (Printing LIS, Bitonic, String Chain).

Bottom line: Watch DP 1, 3, 4, 5, 6, 7, 8, 9, 10 strictly in sequence during Days 1–3 so you never miss a foundational trick, then cherry-pick the remaining core templates on Days 4–5.