# RouteGuard Lab — Portfolio V1

A static, beginner-friendly preview of the native Phase 5 C++ engine. The website is ready to publish without a Node build, backend server, or WebAssembly. The C++ engine and benchmark tools are unchanged.

## Quick preview (Windows)
From the existing project directory:
```powershell
Start-Process .\docs\portfolio\index.html
```
The four website files work directly in a browser. Select each lab, change the scenario, inspect an AS, and switch benchmark scenarios.

## Publish
Recommended before the interview: create a separate public GitHub repository named `routeguard-lab-demo`. Upload the **contents** of `docs/portfolio/` to its root using GitHub's Add file > Upload files. Commit to main. In Settings > Pages, choose Deploy from a branch, select main and /(root), then Save. When the Pages deployment completes, use its actual URL. This publishes synthetic example results, not the coursework code or benchmark fixtures. The original local project can remain private until permission and Git history are reviewed.

Alternatively, if you already have clearance to publish the original project and its Git history is free of restricted data, commit this update, push to your existing repository, then set Pages to main and /docs. Open the generated Pages URL with /portfolio/ appended. Publishing only a folder through Pages does NOT hide other files in a public repository. Review course policy and data redistribution rights before making it public.

## Regenerate data (optional)
From the original project root, using GCC and Python:
```powershell
g++ -std=c++23 -O2 -Iinclude scripts/export_portfolio.cpp src/engine.cpp src/security.cpp src/resilience.cpp -o build/portfolio_export.exe
python scripts/generate_portfolio.py --exe build/portfolio_export.exe
node tests/portfolio.cjs
```
The exporter recreates four outage and five ROV adoption snapshots via native Phase 5 APIs, including per-AS selected paths and the decision log. The Python script adds recorded Windows benchmark timings and serializes them to a local JS data asset so the site works both from disk and from static hosting. Historical timing figures are not independently remeasured here. The Node smoke test uses a mock DOM and verifies control logic, not actual browser rendering.

## Limitations
- Precomputed snapshots only. The browser does not execute C++.
- Synthetic demo topologies and documentation address range; no public topology dataset included.
- Route availability counts are at AS level, not measured traffic or end-to-end packet reachability.
- Resilience score is legitimate-route retention relative to the baseline, including failed systems.
- Native core remains IPv4 and static, with simplified local ROA validation, not live RPKI.
- The full roadmap resumes at Phase 6 after the interview. WebAssembly and user-defined experiments remain planned.

## 30-second interview explanation
RouteGuard Lab is an offline C++ routing and resilience simulator that began as a coursework project. I modularized the simulation, implemented explicit routing policy checks, and optimized propagation using a topological traversal and sorted route tables. On my Windows machine, the largest reference benchmark dropped from a single 35.095-second run to a median of 4.008 seconds across three runs, while all 2.96 million entries matched. I also added origin validation, route decision tracing and simulated failures. The current public preview makes the actual precomputed results accessible to nontechnical users; the long-term plan is live browser simulation through WebAssembly.
