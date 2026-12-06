# RouteGuard Lab (development)

A C++ routing simulator originating from a university coursework project, being extended into a network resilience and security analysis platform. Phase 1 retains the original static routing and simplified ROV model. The planned browser interface and analysis features are not implemented yet.

## Build and test
Requires a C++23-capable compiler, CMake 3.20+, and Python 3 for tests. From the project root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

On Windows with Visual Studio use `build/Release/bgp_sim.exe`; with single-configuration generators use `build/bgp_sim.exe`. Linux: `build/bgp_sim`.

## Run and benchmark
Keep the original coursework `bench/` folder locally. It is intentionally ignored by Git until redistribution rights have been checked. The topology files are byte-identical; the runner uses the one under `bench/prefix`. Keep all original fixtures for now. A fresh checkout can run the synthetic smoke test without these datasets.

```sh
python scripts/benchmark.py --exe build/bgp_sim --scenario all
```

For the Windows Visual Studio generator replace the executable path with `build/Release/bgp_sim.exe`. For lower memory use on the largest reference, the supplied Bash comparison script can also be used on Linux/WSL. The Python comparator keeps row fingerprints in memory and may require substantial RAM.

Direct usage:

```sh
build/bgp_sim bench/prefix/CAIDAASGraphCollector_2025.10.15.txt bench/prefix/anns.csv bench/prefix/rov_asns.csv output.csv
```

The simulator returns nonzero on missing input, detected provider-customer cycles, or exceptions. Benchmark verification is a separate command. Existing parser and routing limitations remain; do not use as a production router.

See `ROADMAP.md`, `CHANGELOG.md`, and `docs/decisions.md`.
