"""Regenerate portfolio snapshots using the native exporter executable."""
import argparse
import json
from pathlib import Path
import subprocess

parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--exe',required=True,type=Path)
args=parser.parse_args()
data=json.loads(subprocess.check_output([str(args.exe.resolve())],text=True))
assert len(data['resilience'])==4 and len(data['security'])==5
assert all(len(r['nodes'])==4 for r in data['resilience'])
assert all(len(r['nodes'])==6 for r in data['security'])
assert all(sum(r[k] for k in ('legitimate','invalid','other','unreachable'))==6 for r in data['security'])
# Historical measurements supplied by the project owner during Windows development.
data['benchmarks']=[
 {'name':'Prefix','rows':78022,'times':[2.314,2.119,1.020]},
 {'name':'Subprefix','rows':155385,'times':[2.631,2.011,1.002]},
 {'name':'Many','rows':2963832,'times':[35.095,24.557,4.008]}
]
dest=Path(__file__).resolve().parents[1]/'docs'/'portfolio'/'results.js'
dest.write_text('window.ROUTEGUARD_DATA = '+json.dumps(data,separators=(',',':'))+';\n',encoding='utf-8')
print(f'Regenerated {dest}')
