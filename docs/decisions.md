# Architecture decisions

1. Keep the original C++ engine and reference fixtures as a regression baseline. Preserve original coursework attribution; distinguish later independent extensions and AI-assisted work. Verify publishing permissions before uploading coursework code or data.
2. Separate simulation from benchmark comparison to eliminate hidden shell dependency and false success on comparison failure. Preserve output format.
3. Use CMake and dependency-free Python smoke tests initially; consider GoogleTest during module refactoring. No external packages required at this stage.
4. Prefer a single native and WebAssembly-compatible engine. Browser workers and static hosting are planned, not verified. Avoid mandatory backend costs.
5. Design for nontechnical visitors using original synthetic scenarios, with advanced configuration available separately. All displayed results should come from actual engine runs or explicitly labeled precomputed results.
6. Distinguish experimental resilience metrics from established industry ratings. Use controlled simulations only; document methodology and limitations.
7. Keep local Git history and avoid public pushes until final review. Never fabricate commits or claim unverified results.
