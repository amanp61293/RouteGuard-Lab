import argparse
from pathlib import Path
import subprocess
import time
import tempfile
import hashlib
import collections
p = argparse.ArgumentParser()
p.add_argument('--exe', required=True, type=Path)
p.add_argument('--scenario', choices=['prefix','subprefix','many','all'], default='all')
a = p.parse_args()
root = Path(__file__).resolve().parents[1]
data = root/'bench'
def fingerprint(path):
    # Compare normalized rows as a multiset, including duplicates.
    with path.open('rb') as f:
        return collections.Counter(hashlib.sha256(b''.join(line.split())).digest() for line in f)
with tempfile.TemporaryDirectory() as tmp:
    for name in (['prefix','subprefix','many'] if a.scenario=='all' else [a.scenario]):
        output = Path(tmp)/'output.csv'
        t = time.perf_counter()
        subprocess.run([str(a.exe.resolve()), str(data/'prefix'/'CAIDAASGraphCollector_2025.10.15.txt'), str(data/name/'anns.csv'), str(data/name/'rov_asns.csv'), str(output)], check=True)
        elapsed = time.perf_counter()-t
        expected = fingerprint(data/name/'ribs.csv')
        count = sum(expected.values())-1
        actual = fingerprint(output)
        if expected != actual:
            raise SystemExit(f'{name}: FAIL')
        print(f'{name}: PASS, {count:,} rows, engine + CSV {elapsed:.3f}s', flush=True)
