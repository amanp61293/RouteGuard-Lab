# Development log

## Phase 1
- Added CMake and CTest with Python synthetic smoke test (route propagation, argument errors, missing files, input overwrite rejection, cycle rejection).
- Kept routing selection and propagation behavior unchanged; changed CLI, failure handling and loop index types.
- Removed embedded shell benchmark execution. Added standalone Python multiset fingerprint comparison with nonzero failure exit.
- Excluded coursework fixtures and generated artifacts from Git; original archive remains the local backup.
- GCC 14.2 Release build: no warnings reported. CTest 1/1 passed.
- Prefix: 78,022 rows, 0.821 s. Subprefix: 155,385 rows, 1.039 s. Both matched via Python comparator.
- Many: 2,963,832 rows, 15.29 s, 560,144 KiB peak RSS, matched via LC_ALL=C sort and diff -b after CRLF normalization. Python comparator not independently exercised on largest dataset.
- Timings include input, simulation and output, exclude comparison; single measurements, not speedup claims.
- Six topology files have identical SHA-256: 71db4f761991bb63f540bf07a78bce85781a458a57d9823f27730f1f63bf66e2. Physical cleanup deferred to avoid deleting local fixtures.
- Windows build and WebAssembly not verified. Full parser validation and deeper routing tests deferred.

## Phase 1 Windows verification (user-reported)
- CTest passed; prefix 78,022 rows / 2.314 s; subprefix 155,385 rows / 2.631 s; many 2,963,832 rows / 35.095 s. All reference comparisons passed.

## Phase 2
- Extracted reusable routeguard_core library, models, file I/O and single-use Simulation class. Removed global ROV and announcement state. Retained staged propagation and existing CSV format.
- Added explicit provider/peer export restrictions and path-loop rejection. Duplicate identical origin announcements collapse; conflicting flags for the same origin/prefix are rejected.
- Added strict integer, relationship, announcement header, IPv4 CIDR syntax and ROV flag parsing, and file error checks. Existing signed integer ASN range and static model retained.
- Added dependency-free C++ policy tests and Python input-validation suite; CTest 3/3 passed with GCC 14.2 Release.
- Prefix and subprefix matched reference using Python comparator (0.738 s and 1.168 s single engine+CSV runs); many matched all 2,963,832 rows using normalized sorted comparison after Python comparator timed out. No speedup claim.
- Optional hash-verified topology cleanup script tested in preview and apply modes; prefix benchmark passed after cleanup. Windows verification pending.
- Emscripten not installed in validation environment; WASM compilation and browser performance unverified. Native library boundary prepares for later bindings.

## Phase 2 Windows verification (user-reported)
- All tests and benchmarks passed. Prefix 2.119 s, subprefix 2.011 s, many 24.557 s. Single runs including CSV generation.

## Phase 3
- Replace recursive cycle detection and repeated graph scans with Kahn topological ordering; upward reverse order, peer pass, downward forward order.
- Keep sorted route vectors and use binary search; compare prospective paths without materializing rejected candidates. Peer updates are immediate because peer routes cannot replace or be re-exported as self/customer routes.
- Add stage timings and exact normalized external merge comparison; support --repeat and median/min/max. Row order is no longer identical, but multiset equivalence is preserved for all supplied fixtures.
- GCC 14.2 Release: CTest 3/3 passed; expanded tests include topology versus ASN ordering, equal-path tie break, sorted prefixes, isolated origins and a 10,000-node chain.
- All reference comparisons passed using the new Python comparator: 78,022 / 155,385 / 2,963,832 rows. Prefix repeated median 0.577 s; subprefix 0.601 s; many 3.890 s (single runs for latter two).
- Separate same-environment /usr/bin/time comparison (engine + CSV, peak RSS KiB): prefix Phase 2 median 1.34 s / 40,832 KiB vs Phase 3 0.74 s / 30,956 KiB; subprefix 1.28 s / 58,880 KiB vs 0.66 s / 40,044 KiB (three runs each). Many single paired measurements 16.96 s / 560,848 KiB vs 4.91 s / 475,240 KiB. Repeated many baseline interrupted by execution time limit; no definitive median or universal speedup claim. Runtime varies with environment.
- Windows Phase 3 and WASM verification pending. No multithreading, full ROA validation or dynamic routing added.

## Phase 4 — Security foundation
- Added IPv4 CIDR normalization, local ROA validation, longest-prefix lookup, deterministic ROV adoption selection and destination-specific impact counts.
- Added fixed synthetic security demo and two CTest targets; 5/5 CTest suites and all three reference benchmarks passed in Linux.
- Phase 3 Windows benchmark medians (three successful runs per scenario): prefix 1.020s, subprefix 1.002s, many 4.008s. Phase 1/2 Windows baselines were single runs.
- Configurable experiments, real RPKI verification and browser execution are not implemented in this update.

## Phase 5
- Added selective candidate decision tracing, static node/link outage evaluation, connectivity/path-change counts and baseline legitimate-route retention score.
- Added original redundant-provider demonstration and automated resilience assertions (including origin failure, undefined score, invalid link and ROV rejection).
- Linux Release: 7/7 CTest tests and all 3 reference benchmarks pass (78,022; 155,385; 2,963,832 rows). Windows Phase 5 pending.
- User reported Phase 4 local checks successful; Phase 3 Windows nine regression runs passed, medians 1.020/1.002/4.008 seconds. Earlier Phase 1 and 2 timings were single runs, so comparisons are preliminary.

## Interim Portfolio V1
- Added static dependency-free HTML/CSS/JS preview and native snapshot exporter; no existing engine changes. Nine scenarios and trace generated using Phase 5 C++ code.
- Verified snapshots and UI logic in a mock DOM. Browser runtime unavailable in validation environment; local browser QA and external deployment pending.
- No source coursework datasets bundled. Existing Windows performance history shown with timing qualifications.
