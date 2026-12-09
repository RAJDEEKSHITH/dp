# g++ Commands for DSA & CP

Compiler: `g++` 15.2.0 (MinGW-w64) at `C:\mingw64\bin`. Examples use `sol.cpp`; change the name to match your file.

---

## 1. Compile and run (simplest)

```powershell
g++ sol.cpp            # creates a.exe
.\a.exe                # run it
```
- **When:** quick test of a tiny program.
- **Note:** without `-o`, the output is always `a.exe`, so it gets overwritten every time.

## 2. Name the output: `-o`

```powershell
g++ sol.cpp -o sol
.\sol.exe
```
- **When:** always. It keeps one `.exe` per problem.

## 3. Pick the C++ standard: `-std=`

```powershell
g++ -std=c++17 sol.cpp -o sol
g++ -std=c++20 sol.cpp -o sol
```
- **When:** always. Use the same standard you'll pick on the judge (C++17 is the safest).
- `c++20` adds things like `ranges` and `contains()` on `map`/`set`.

## 4. Optimise: `-O2`

```powershell
g++ -std=c++17 -O2 sol.cpp -o sol
```
- **When:** checking whether your solution is fast enough. Most judges compile with `-O2`.
- **Don't use with `-g`** when debugging: optimisation reorders code, so the debugger jumps around.

## 5. Warnings: `-Wall -Wextra -Wshadow`

```powershell
g++ -std=c++17 -Wall -Wextra -Wshadow sol.cpp -o sol
```
- **When:** always while practising. Catches real bugs:
  - `-Wall`: unused variables, missing `return`, `=` used where you meant `==` in an `if`.
  - `-Wextra`: comparing `int` with `size_t` (e.g. `i < v.size()`), unused parameters.
  - `-Wshadow`: a local variable hides another with the same name (e.g. `n` inside a loop hiding the global `n`). This is a common CP bug.

## 6. Bounds checking: `-D_GLIBCXX_DEBUG`

```powershell
g++ -std=c++17 -D_GLIBCXX_DEBUG sol.cpp -o sol
```
- **When:** your program crashes or gives random output. A `v[i]` with `i` out of range then stops with a clear error, instead of silently reading garbage.
- **Slow.** Use it only for debugging, never for timing.

## 7. Debugger: `-g` + `gdb`

```powershell
g++ -std=c++17 -g sol.cpp -o sol
gdb .\sol.exe
```
Inside gdb:
| Command | Does |
|---|---|
| `run` | start the program (`run < input.txt` to feed input) |
| `bt` | after a crash: shows which line and which function calls led there |
| `break 25` | pause at line 25 |
| `next` / `step` | next line / go inside a function call |
| `print x` | show the value of `x` |
| `quit` | exit |

- **When:** a crash (segfault) and you don't know which line causes it. `run` then `bt` usually answers it.

## 8. Bigger stack for deep recursion: `-Wl,--stack=`

```powershell
g++ -std=c++17 -O2 -Wl,--stack=268435456 sol.cpp -o sol
```
- **When:** recursive DP (memoisation) or DFS on big input crashes with no message.
- The default Windows stack is only **1 MB**, while Linux judges usually allow much more. This flag sets it to 256 MB locally, so your PC behaves like the judge.

## 9. Local-only debug prints: `-DLOCAL`

```cpp
#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << (x) << endl
#else
#define dbg(x)
#endif
```
```powershell
g++ -std=c++17 -DLOCAL sol.cpp -o sol
```
- **When:** you want `dbg(dp[i])` prints on your PC that vanish automatically on the judge (the judge doesn't define `LOCAL`).

---

## 10. Input / output files

**PowerShell** (no `<` support):
```powershell
Get-Content input.txt | .\sol.exe                  # read input from file
Get-Content input.txt | .\sol.exe > output.txt     # also save output
```
**Git Bash / cmd** (`<` works):
```bash
./sol.exe < input.txt > output.txt
```
- **When:** sample input is long, and you don't want to paste it every run.

## 11. Compare your output with the expected answer

```powershell
fc.exe output.txt expected.txt                     # PowerShell / cmd
```
```bash
diff output.txt expected.txt                       # Git Bash
```
- **When:** outputs look the same but the judge says WA. These commands show the exact differing line (extra space, missing newline, and so on).
- Write `fc.exe`, not `fc`. In PowerShell, plain `fc` runs a different command (Format-Custom).

## 12. Measure running time

```powershell
Measure-Command { Get-Content input.txt | .\sol.exe } | Select-Object TotalMilliseconds
```
```bash
time ./sol.exe < input.txt
```
- **When:** checking TLE risk on a large test. Compile with `-O2` first, otherwise the timing is misleading.

---

## Ready-made combos

**Practice / debug build** (catches the most bugs):
```powershell
g++ -std=c++17 -Wall -Wextra -Wshadow -D_GLIBCXX_DEBUG -g -DLOCAL sol.cpp -o sol
```

**Judge-like build** (speed check before submitting):
```powershell
g++ -std=c++17 -O2 -Wall -Wl,--stack=268435456 sol.cpp -o sol
```

**Compile + run with input in one line** (PowerShell):
```powershell
g++ -std=c++17 -O2 -Wall sol.cpp -o sol; if ($?) { Get-Content input.txt | .\sol.exe }
```

---

## Common errors

| Message | Usual cause |
|---|---|
| `bits/stdc++.h: No such file or directory` | spelled wrong, or not compiling with g++ |
| `undefined reference to std::...` | used `gcc` instead of `g++` |
| `undefined reference to WinMain` | no `main()`, or a typo like `int mian()` |
| `Permission denied` when compiling | the old `sol.exe` is still running; close it |
| crashes with no output | out-of-range index (step 6) or stack overflow (step 8) |
| `'g++' is not recognized` | `C:\mingw64\bin` missing from PATH, or the terminal was opened before PATH changed |
