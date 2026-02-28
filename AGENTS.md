# AGENTS.md - Project Rules (MUST FOLLOW)

You are working on a C++17 course project.

Hard rules:
1) Do NOT change public interfaces once created in include/ unless explicitly requested.
2) Every feature must come with tests. If you add code, you add/update tests.
3) All CLI outputs must be stable and machine-checkable.
   - Success: [OK] ...
   - Failure: [ERR:CODE] ...
4) Keep changes small and incremental. One task per iteration.
5) Before finishing, run: cmake configure + build + ctest, and report results.
6) No third-party dependencies unless explicitly approved.
7) Prefer readable, explainable algorithms (course defense ready).