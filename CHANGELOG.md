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
