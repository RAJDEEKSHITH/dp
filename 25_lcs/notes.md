# 🧠 How to Calculate Time & Space Complexity in Recursion & DP

Thinking about Big-O complexity doesn't require complex math—it comes down to visualizing the **Recursion Tree** 🌳.

Every recursive function has two simple questions to answer for Time and Space:

---

## 📏 1. How do we get Space Complexity: `O(N + M)`?

> 💡 **Rule of Thumb:** For recursion, **Space Complexity = Maximum Depth of the Recursion Tree** (how many function calls sit in the computer's memory stack at the same time before hitting a base case).

Look at the `solveRec(i, j)` function:

- You start at `(N - 1, M - 1)`.
- In each step, you subtract `1` from `i` **OR** subtract `1` from `j`.
- Imagine walking down a staircase where you have `N` steps on the left and `M` steps on the right, and you take **1 step at a time** until one side hits `0`.

### 🔍 Worst-Case Path Example

Suppose `s1 = "abc"` (`N=3`) and `s2 = "def"` (`M=3`). You reduce `i` all the way down, and then reduce `j` all the way down:

```text
(3, 3) → (2, 3) → (1, 3) → (1, 2) → (1, 1) → (0, 1)
```

*(Base case hit!)*

- How many steps did that single branch take to reach the bottom? At most **`N + M`** steps.
- Because the computer only explores *one* branch at a time (Depth-First), it never needs more than **`N + M`** slots in the call stack.

---

## ⏱️ 2. How do we get Time Complexity: `O(2^(N + M))`?

> 💡 **Rule of Thumb:** **Time Complexity = Total Number of Nodes (calls) in the Recursion Tree**.

Look at what happens in `solveRec` when characters do **not** match:

```cpp
int skipS1 = solveRec(i - 1, j); // Branch 1
int skipS2 = solveRec(i, j - 1); // Branch 2
```

Every single mismatch splits **1 function call into 2 new function calls**.

### 📊 Tracing Calls at Each Level of the Tree

- **Level 0 (Start):** `1` call (`2^0`)
- **Level 1:** splits into `2` calls (`2^1`)
- **Level 2:** each splits into 2 → `4` calls (`2^2`)
- **Level 3:** each splits into 2 → `8` calls (`2^3`)
- ...
- **Level K:** `2^K` calls

From the Space Complexity step above, we already know the maximum depth (levels) of this tree is `K = N + M`.

If a tree splits by **2** at every level, and has **`N + M`** levels, the total number of calls at the bottom is roughly:

\[
2 \times 2 \times 2 \dots \text{(repeated } N + M \text{ times)} = O(2^{N + M})
\]

---

## ⚡ 3. How does Memoization change this to `O(N × M)`?

With Memoization (`dp[i][j]`), you add a rule: **"Never solve the same `(i, j)` pair twice."**

Instead of a massive branching tree, ask yourself: **How many unique `(i, j)` combinations can possibly exist?**

- `i` can be anything from `0` to `N - 1` (`N` choices).
- `j` can be anything from `0` to `M - 1` (`M` choices).

Total unique combinations = **`N × M`**.

Since every `(i, j)` state is computed once in `O(1)` time and then looked up from the `dp` array in `O(1)` time, the total work drops from exponential `O(2^(N+M))` down to **`O(N × M)`**.

---

## 🎯 Summary Mental Model & Pattern for Interviews

Whenever you see a recursive function, ask these **3 questions**:

1. **🌿 How many branches per call?**
   - *(e.g., 2 recursive calls → base is **2**)*

2. **📉 How deep does one path go before hitting `return`?**
   - *(e.g., shrinks by 1 across `N+M` items → depth is **`N + M`**)*
   - **Space Complexity** = `Depth = O(N + M)`
   - **Time Complexity** = `Branches^Depth = O(2^(N + M))`

3. **📦 With Memoization:**

   \[
   \text{Time} = (\text{Number of unique states}) \times (\text{Work per state}) = (N \times M) \times O(1) = O(N \times M)
   \]