# CP Practice

My competitive programming practice, mostly following Striver's A2Z DSA Sheet
(takeuforward.org).

```
Striver A2Z/      solutions organised by sheet topic
Random Practice/  other practice problems
complexity.py     time & space complexity analyzer (see below)
```

---

# complexity.py: Time & Space Complexity Analyzer

`complexity.py` is a single-file tool (Python 3.9+, no installs needed) that:

1. **Estimates Big-O** time and space complexity of every function by reading the code.
2. **Shows which line costs what**: a breakdown, or the full code annotated line by line.
3. **Measures real numbers** by compiling and running your program: runtime in **ms**,
   memory in **KB / MB / bytes**, shown like LeetCode / Codeforces.
4. **Runs a scaling test** on growing inputs to check the Big-O against real timings,
   and exports the data as CSV / JSON.

Supported languages: **C, C++, Java, JavaScript, Python** (static analysis also works for
C# and TypeScript, but those cannot be run).

---

## Quick start

```bash
python3 complexity.py "Striver A2Z/Array/Optimal_Second_Largest.cpp"
```

Example output:

```
▶ int secondLargest(vector<int>& nums)   line 6
    Time   O(n)          dominated by L21
    Space  O(1)          only a fixed number of variables

  Overall (via main()):  Time O(n)   Space O(1)
```

<details>
<summary><b>Measured on this machine</b> (click to expand)</summary>

```
     run    wall (ms)    CPU (ms)   memory (KB)  memory (MB)  exit
       1        3.390       2.006         1,616         1.58  0
       ...
    ┌─ Result ──────────────────────────────────────
    │ Status    Finished OK
    │ Runtime   0 ms
    │ Memory    1.58 MB   (exact: 1,654,784 bytes = 1,616 KB, whole process)
    │ Big-O     time O(n) · space O(1)  (static estimate)
    └───────────────────────────────────────────────
```

</details>

---

## All commands

### 1. Big-O analysis

| Command | What it does |
|---|---|
| `python3 complexity.py file.cpp` | Big-O for every function **+** real time/memory measurement |
| `python3 complexity.py file.cpp --no-run` | Big-O only, does not compile or run (short form: `-n`) |
| `python3 complexity.py file.cpp -d` | Breakdown: only the lines that matter (loops, costly calls) |
| `python3 complexity.py file.cpp -d -a` | Breakdown including every O(1) statement |
| `python3 complexity.py file.cpp -l` | **Full code, line by line**, with the cost of every line |
| `python3 complexity.py file.cpp -f secondLargest` | Only one function (`-f` can be repeated) |
| `python3 complexity.py file.cpp -l -f merge -f mergeSort` | Line-by-line view of two functions |
| `python3 complexity.py "Striver A2Z"` | Every supported file in a folder (recursive) |
| `python3 complexity.py a.cpp b.py C.java` | Several files at once |
| `cat file.py \| python3 complexity.py - --lang py` | Read code from stdin (needs `--lang`) |
| `python3 complexity.py file.h --lang cpp` | Force the language when the extension is unusual |
| `python3 complexity.py file.cpp --no-color` | Plain text output (for saving to a file) |
| `python3 complexity.py -h` | Show built-in help |

Languages for `--lang`: `c`, `cpp`, `java`, `cs`, `js`, `ts`, `py`.

### 2. Real time & memory measurement (runs by default)

| Command | What it does |
|---|---|
| `python3 complexity.py file.cpp` | Compile with `clang++ -O2 -std=c++17`, run 5 times, show ms / KB / MB |
| `python3 complexity.py file.cpp -i input.txt` | Feed `input.txt` to the program's stdin (`cin`, `input()`, `Scanner`) |
| `python3 complexity.py file.cpp -i input.txt --show-output` | Also print what the program printed |
| `python3 complexity.py file.cpp --repeat 20` | Run 20 times instead of 5 (steadier numbers) |
| `python3 complexity.py file.cpp --timeout 2` | Time limit per run in seconds (default 10), shows *Time Limit Exceeded* |

### 3. Scaling test (how time & memory grow with n)

The program must **read its input** (e.g. `cin >> n` then `n` numbers). The tool generates
random inputs of each size, runs the program and fits the growth rate:

| Command | What it does |
|---|---|
| `python3 complexity.py file.cpp --sizes 1e3,1e4,1e5,1e6` | Run with n = 1,000 … 1,000,000 |
| `python3 complexity.py file.cpp --sizes 1e4,1e5 --gen array` | Input: `n` then n random numbers (default) |
| `python3 complexity.py file.cpp --sizes 1e4,1e5 --gen sorted` | Input: `n` then n **sorted** numbers |
| `python3 complexity.py file.cpp --sizes 10,20,30 --gen n` | Input: just the number `n` |
| `python3 complexity.py file.cpp --sizes 1e3,1e5 --gen string` | Input: a random lowercase string of length n |
| `python3 complexity.py file.cpp --sizes 100,500 --gen matrix` | Input: `n n` then an n × n grid of digits |
| `python3 complexity.py file.cpp --sizes 1e3,1e4 --gen "python3 gen.py {n}"` | Your own generator; `{n}` is replaced by the size |
| `python3 complexity.py file.cpp --sizes 1e3,1e4,1e5 --repeat 3` | 3 runs per size (median is used) |

Example:

```
             n    wall (ms)     CPU (ms)  your code (ms)  memory (KB)  memory (MB)  exit
        20,000       62.542       60.683          58.588        1,744         1.70  0
        40,000      176.743      174.992         172.789        1,824         1.78  0
        80,000      580.741      578.655         576.787        1,984         1.94  0

    time   grows ≈ n^1.65 (largest two sizes: n^1.74)  → static estimate O(n²)  ✓ consistent
```

### 4. Export the data

| Command | What it does |
|---|---|
| `python3 complexity.py file.cpp --csv data.csv` | Save every run as CSV (opens in Excel / Google Sheets) |
| `python3 complexity.py file.cpp --json data.json` | Save every run as JSON |
| `python3 complexity.py file.cpp --sizes 1e3,1e4,1e5 --csv scaling.csv` | Save the scaling test, ready for a chart |
| `python3 complexity.py file.cpp --no-color > report.txt` | Save the whole report as text |

Columns: `file, lang, n, run, wall_s, cpu_s, peak_bytes, exit_code, timed_out,
static_time, static_space, baseline_wall_s, baseline_peak_bytes`.

---

## Reading the output

| Symbol / word | Meaning |
|---|---|
| `★` | This line decides the function's total complexity |
| `× O(n)` | The loop runs O(n) times |
| `Σ O(n) total` | Amortized: the inner loop runs O(n) times **in total**, not per outer iteration |
| `↳ ...` | Why the loop runs that many times |
| `⇒ O(n²)` | Total cost of that line over the whole run |
| **wall (ms)** | Real elapsed time |
| **CPU (ms)** | Time the processor actually spent on the program |
| **memory** | Peak memory of the whole process (includes runtime overhead) |
| **start-up** | Time / memory of an empty program in the same language |
| **your code** | Measured time minus start-up, roughly what an online judge reports |
| **Runtime 0 ms** | Your code is faster than the timer can measure (normal for small inputs) |

## What it detects

- Loops: linear `O(n)`, nested, halving/doubling `O(log n)`, `i*i <= n` `O(√n)`,
  fixed-size loops like `i < 26` `O(1)`, harmonic steps (sieve).
- Amortized patterns: sliding window, two pointers, monotonic stack, BFS/DFS over adjacency lists.
- Recursion: divide & conquer (merge sort, binary search, master theorem),
  `fib`-style `O(2ⁿ)`, memoization/DP, subsets `O(2ⁿ)`, permutations `O(n!)`, tree/graph DFS.
- Library costs: `sort` `O(n log n)`, `set`/`map` `O(log n)`, hash maps `O(1)`,
  `find`/`erase`/`in list` `O(n)`, `heapq`, `bisect`, …
- Space: arrays/vectors of size n, containers that grow in loops, recursion stack, memo tables.

## Limitations

- The Big-O is a **heuristic estimate** from reading the code; unusual code can fool it.
- All input sizes (n, m, V, E) are reported as **n**, so `O(n·m)` shows as `O(n²)`.
- Real timings vary a little on every run and differ from online-judge servers.
- Measurement runs your program; programs with hard-coded input (fixed arrays in `main`)
  finish in ~0 ms and do not change with `--sizes`.
