# Development roadmap

- [x] Phase 1: CMake, CLI, smoke test, three reference scenarios, baseline measurements, Git exclusions and continuity documents.
- [x] Phase 2 native implementation: Modular C++ engine, stricter parsing, explicit export policy, path-loop prevention, focused tests, all three reference comparisons, optional fixture migration script. Windows verification reported passed.
- [ ] Early WebAssembly compatibility check: Emscripten toolchain unavailable in Phase 2 environment; verify before browser integration.
- [x] Phase 3 native implementation: topological traversal, sorted route lookup, deferred candidate allocation, stage timings and repeated disk-backed benchmark comparisons. All reference outputs and tests passed in Linux; Windows regression verification passed (9/9 runs).
- [x] Phase 4 security foundation: Local ROA validation, longest-prefix matching, fixed synthetic demonstration and ROV adoption analysis. Linux verification passed; Windows pending.
- [ ] Configurable security experiments: integrate with Phase 6 experiment management.
- [ ] Phase 5: Selective route decision tracing, network failure and dependency analysis, transparent experimental resilience metrics.
- [ ] Phase 6: Reproducible defensive policy experiments, structured exports, seeds, topology and engine version metadata.
- [ ] Phase 7: WebAssembly bindings and Web Workers, native/browser parity, memory and cancellation tests. Prefer static hosting if viable; revisit backend only if necessary.
- [ ] Phase 8: React/TypeScript beginner tutorials, original synthetic preloaded networks, one-click scenarios, explorer, advanced workbench, engineering overview, local experiment history.
- [ ] Phase 9: Integration, accessibility, CI, deployment, dataset licensing and reproducibility checks.
- [ ] Phase 10: Original engineering case study, final portfolio docs, verified resume bullets, and comprehensive interview guide after development.

No mandatory accounts or paid hosting. Full-scale browser execution is conditional on measured feasibility. Local native CLI remains available. Commit locally at each verified milestone; publish only when ready.
