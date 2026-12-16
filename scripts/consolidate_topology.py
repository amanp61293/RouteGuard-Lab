"""Optional local cleanup; retain the benchmark runner's canonical topology."""
import argparse
import hashlib
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--apply', action='store_true', help='Remove verified byte-identical copies')
args = parser.parse_args()
root = Path(__file__).resolve().parents[1] / 'bench'
canonical = root / 'prefix' / 'CAIDAASGraphCollector_2025.10.15.txt'
if not canonical.is_file():
    raise SystemExit('Canonical topology missing; no files removed.')

def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').digest()

reference = digest(canonical)
for folder in ('prefix', 'subprefix', 'many'):
    for path in sorted((root / folder).glob('CAIDAASGraphCollector_*.txt')):
        if path == canonical:
            continue
        if digest(path) != reference:
            print(f'KEEP (different data): {path}')
            continue
        print(f'{"REMOVE" if args.apply else "WOULD REMOVE"}: {path}')
        if args.apply:
            path.unlink()
print('Canonical topology retained:', canonical)
