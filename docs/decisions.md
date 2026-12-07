# Architecture decisions

1. Keep the original C++ engine and reference fixtures as a regression baseline. Preserve original coursework attribution; distinguish later independent extensions and AI-assisted work. Verify publishing permissions before uploading coursework code or data.
2. Separate simulation from benchmark comparison to eliminate hidden shell dependency and false success on comparison failure. Preserve output format.
3. Use CMake and dependency-free Python smoke tests initially; consider GoogleTest during module refactoring. No external packages required at this stage.
4. Prefer a single native and WebAssembly-compatible engine. Browser workers and static hosting are planned, not verified. Avoid mandatory backend costs.
5. Design for nontechnical visitors using original synthetic scenarios, with advanced configuration available separately. All displayed results should come from actual engine runs or explicitly labeled precomputed results.
6. Distinguish experimental resilience metrics from established industry ratings. Use controlled simulations only; document methodology and limitations.
7. Keep local Git history and avoid public pushes until final review. Never fabricate commits or claim unverified results.

8. Use a reusable native library with single-use Simulation instances and private state. Keep original staged routing and CSV compatibility; reject path loops and enforce export policies explicitly.
9. Use dependency-free C++ checks and Python integration tests for now rather than adding GoogleTest before it is needed. Checks remain active in Release builds.
10. Keep the benchmark runner's canonical topology and provide opt-in, hash-verified cleanup. Never ship course fixtures in update archives.
11. Defer actual Emscripten compilation until a toolchain is available; native modularization alone is not evidence of WASM compatibility.

12. Use topological scheduling under the static commercial routing model. Providers precede customers in the order; reverse it for upward propagation. Peer routes cannot displace exportable self/customer routes, so immediate peer updates are safe under these policies. Revisit scheduling if dynamic withdrawals or policy changes are introduced.
13. Prefer sorted route vectors to per-node hash maps to avoid additional route indexing memory; insertion remains linear and lookup logarithmic. Materialize only accepted routes. Simulation is noncopyable/nonmovable because its ordering holds pointers to owned graph nodes.
14. Exact normalized external merge comparison bounds chunk memory and preserves multiplicity. It consumes temporary disk space; repeat timings measure engine and CSV only.

## Phase 4 security model
- Keep legacy routing core and CSV interface unchanged; security functions are a separate module. Local ROA validation returns three states, with only invalid mapped to the legacy Boolean.
- Use IPv4 only, canonicalize prefixes in the new API, and perform longest-prefix lookup over the selected per-prefix routes. Impact is a destination-specific AS count, not traffic or forwarding-path validation.
- Use a fixed six-node synthetic demonstration with documentation addresses, and seeded nested adoption sets. Originated routes are not filtered at their own origin. Full experiment configuration is deferred to Phase 6.
- Linux: all five CTest targets and three legacy regression comparisons passed. Windows pending.
