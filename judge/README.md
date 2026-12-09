# Complexity Judge

A web-based online judge (ICPC-style) built on top of [`complexity.py`](../complexity.py).
Paste or upload code, add test cases, and get:

- **Verdict per test**: AC, WA, TLE, MLE, RE, CE, OLE (and SA for static-only languages)
- **CPU time, wall time and peak memory** per test, plus "your code" time with the language's start-up cost subtracted
- **Big-O time & space** for every function and overall, with the reason for each estimate
- **Stack analyzer** (C, C++, Python): a traced run on test 1 records every push/pop of the call stack, with a step-by-step replay, stack size over time, the deepest moment and each function's share of the peak
- **Debug mode**: C/C++ built with `-O0 -g -DLOCAL`, AddressSanitizer + UBSan and STL checks (Java `-ea`, Python `-X dev`)
- **Line profile**: each source line's cost, with ★ marking the lines that decide the total
- **Scaling test**: runs the program on growing random inputs, fits the growth on log–log axes and checks it against the static estimate
- **Graphs**: per-test time and memory, function cost comparison, your complexity drawn against common classes, measured scaling curves vs. the predicted curve, and verdict/time history
- **Submissions dashboard** with filters, saved history, JSON/CSV export and shareable links
- **REST API** for CI pipelines and graders (documented in the app's **API** tab)

`complexity.py` is loaded as a library and is not modified.

## Run

The judge has two parts: a Python API that compiles, runs and analyzes code, and a Next.js frontend.

```bash
# 1. judge API (Python 3.9+, standard library only)
python3 judge/server.py                       # http://127.0.0.1:8080

# 2. frontend (Node 20+)
cd judge/web
npm install
npm run dev                                   # http://localhost:3000
# production: npm run build && npm start
```

The frontend forwards `/api/*` to the judge. To use a judge running somewhere else, set
`JUDGE_API_URL` (default `http://127.0.0.1:8080`), e.g. `JUDGE_API_URL=http://judge:8080 npm run build`.
The rewrite is resolved when the app is built, so set it before `npm run build`.

API server options:

```bash
python3 judge/server.py --port 9000 --workers 2
python3 judge/server.py --host 0.0.0.0        # reachable on your LAN
python3 judge/server.py --no-history          # don't save submissions to judge/data/
```

| Language | Judged | Toolchain used |
|---|---|---|
| C++17 / C | yes | clang++ / g++ (`-O2`) |
| Java | yes | javac + java |
| Python 3 | yes | the Python running the server |
| JavaScript | yes | node |
| C#, TypeScript | static Big-O only | none |

## Judging rules

- **Time limit** is checked against CPU time (user + sys). If you set several runs per test, the slowest run is judged.
- **Memory** is the peak resident set size of the whole process.
- **Checkers**: `tokens` ignores whitespace differences (the ICPC default). `lines` compares line by line, ignoring trailing spaces. `exact` compares bytes. `float` accepts absolute or relative error up to ε.
- If a test has no expected output, it is only run and gets `OK`.

## Files

```
judge/
  server.py                 judge API: job queue, sandboxed runner, checkers, Big-O analysis
  stack_hook.c              stack tracer linked into C/C++ (-finstrument-functions)
  stack_trace.py            stack tracer for Python (sys.setprofile)
  data/                     saved submissions (created on first run)
  web/                      Next.js 16 frontend (App Router, TypeScript)
    app/layout.tsx          fonts, metadata, theme bootstrap
    app/page.tsx            entry page
    app/globals.css         design tokens, light + dark theme
    components/JudgeApp.tsx app state, routing (#s/<id>/<tab>, #status, #api), polling
    components/SubmitForm.tsx  editor, test cases, judge settings
    components/CodeEditor.tsx  CodeMirror 6 with the per-line complexity gutter
    components/ResultPanel.tsx verdict, pipeline, KPIs, result tabs
    components/tabs/*       Overview, Tests, Stack, Line profile, Scaling, Compiler
    components/StatusView.tsx  submissions dashboard
    components/ApiView.tsx  API documentation page
    lib/                    API client, types, chart configs (Chart.js), samples
```

## Security

Submitted code runs **on the machine hosting the server**. Each run gets a throw-away working directory, a minimal
environment, and OS limits on CPU time, file size and core dumps. On Linux, memory (address space) is limited too.
These limits match a local judge. They are **not** a hardened sandbox. Before you let people you don't trust submit
code, run the server in a container with no network access:

```bash
docker run --rm --network none -p 8080:8080 -v "$PWD":/app -w /app python:3.12 \
  python judge/server.py --host 0.0.0.0
```

(Install the compilers you need in the image, e.g. `apt-get install -y g++ default-jdk nodejs`.)
