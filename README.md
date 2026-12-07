# RouteGuard Lab (development)

A C++ routing simulator originating from a university coursework project, being extended into a network resilience and security analysis platform. Phase 2 introduces a reusable C++ core, explicit export restrictions, path-loop rejection and validated file parsing while retaining the static routing and simplified ROV model. Phase 3 uses topological traversal, sorted route vectors and deferred candidate allocation. The planned browser interface and analysis features are not implemented yet.

## Build and test
Requires a C++23-capable compiler, CMake 3.20+, and Python 3 for tests. From the project root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

On Windows with Visual Studio use `build/Release/bgp_sim.exe`; with single-configuration generators use `build/bgp_sim.exe`. Linux: `build/bgp_sim`.

## Run and benchmark
Keep the original coursework `bench/` folder locally. It is intentionally ignored by Git until redistribution rights have been checked. The topology files are byte-identical; the runner uses the one under `bench/prefix`. Optional: run `python scripts/consolidate_topology.py` to preview redundant topology removal, then add `--apply` if desired. Keep the original archive as a backup. A fresh checkout can run all three synthetic test suites without these datasets.

```sh
python scripts/benchmark.py --exe build/bgp_sim --scenario all
```

For the Windows Visual Studio generator replace the executable path with `build/Release/bgp_sim.exe`. Use `--repeat 3` for median, minimum and maximum times. Each run is checked against the reference using bounded-size sorted chunks and a disk-backed merge; allow several hundred MB of free temporary disk space for the largest scenario. Timings exclude comparison. CLI output reports load/validation, upward, peer, downward and CSV stages.

Direct usage:

```sh
build/bgp_sim bench/prefix/CAIDAASGraphCollector_2025.10.15.txt bench/prefix/anns.csv bench/prefix/rov_asns.csv output.csv
```

The simulator returns nonzero on missing input, detected provider-customer cycles, or exceptions. Benchmark verification is a separate command. Input supports positive signed 32-bit ASNs, simple unquoted announcement CSV with IPv4 CIDR syntax, and True/False ROV flags. IPv6, CIDR canonicalization, full RPKI validation and dynamic withdrawals are not implemented. The engine models static policy routing, not a production router.

## Architecture
`main.cpp` handles the CLI; `include/routeguard/model.hpp` defines the data model; `src/io.cpp` handles input and CSV output; `src/engine.cpp` implements routing and a single-use `Simulation` object with independent topology and ROV state. CMake builds `routeguard_core` as a reusable library. CTest runs smoke, policy and input-validation suites without third-party test dependencies.

See `ROADMAP.md`, `CHANGELOG.md`, and `docs/decisions.md`.

Phase 3 changes route row order (prefix-sorted within each AS), not the CSV schema; reference checks ignore row ordering and whitespace, retaining duplicates. The single-pass schedule assumes a static provider/customer DAG, standard commercial export policies and a single selected route per exact prefix. Dynamic withdrawals and alternate route tracking remain outside this implementation.
