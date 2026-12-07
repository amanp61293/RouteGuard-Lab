"""Run reference comparisons and report repeatable engine + CSV timings."""
import argparse
import heapq
import itertools
from pathlib import Path
import statistics
import subprocess
import tempfile
import time
from contextlib import ExitStack


def sorted_chunks(path, folder, chunk_size=200_000):
    """External merge sort: bounded RAM, exact normalized rows, duplicates retained."""
    folder.mkdir(exist_ok=True)
    files = []
    with path.open('rb') as source:
        while batch := list(itertools.islice(source, chunk_size)):
            rows = sorted(b''.join(line.split()) for line in batch)
            out = folder / f'{len(files)}.txt'
            with out.open('wb') as dest:
                dest.writelines(row + b'\n' for row in rows)
            files.append(out)
    return files


def compare(expected, actual):
    with ExitStack() as stack:
        a = heapq.merge(*(stack.enter_context(p.open('rb')) for p in expected))
        b = heapq.merge(*(stack.enter_context(p.open('rb')) for p in actual))
        count = 0
        for left, right in itertools.zip_longest(a, b):
            if left != right:
                return False, count
            count += 1
        return True, count - 1  # CSV header


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--exe', required=True, type=Path)
    p.add_argument('--scenario', choices=['prefix','subprefix','many','all'], default='all')
    p.add_argument('--repeat', type=int, default=1, help='Measured runs per scenario (default: 1)')
    args = p.parse_args()
    if args.repeat < 1:
        p.error('--repeat must be positive')
    data = Path(__file__).resolve().parents[1] / 'bench'
    names = ['prefix','subprefix','many'] if args.scenario == 'all' else [args.scenario]
    for name in names:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            expected = sorted_chunks(data/name/'ribs.csv', root/'expected')
            times = []
            for run in range(args.repeat):
                output = root/'output.csv'
                start = time.perf_counter()
                subprocess.run([str(args.exe.resolve()), str(data/'prefix'/'CAIDAASGraphCollector_2025.10.15.txt'), str(data/name/'anns.csv'), str(data/name/'rov_asns.csv'), str(output)], check=True)
                elapsed = time.perf_counter() - start
                with tempfile.TemporaryDirectory(dir=root) as chunks:
                    actual = sorted_chunks(output, Path(chunks))
                    ok, count = compare(expected, actual)
                if not ok:
                    raise SystemExit(f'{name}: FAIL (run {run+1}, first mismatch after {count:,} normalized rows)')
                times.append(elapsed)
                print(f'{name}: PASS, {count:,} rows, engine + CSV {elapsed:.3f}s (run {run+1}/{args.repeat})', flush=True)
            if len(times)>1:
                print(f'{name}: median {statistics.median(times):.3f}s; min {min(times):.3f}s; max {max(times):.3f}s', flush=True)


if __name__ == '__main__':
    main()
