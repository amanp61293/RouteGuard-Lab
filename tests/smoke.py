import csv
import pathlib
import subprocess
import sys
import tempfile
exe = pathlib.Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory() as tmp:
    root = pathlib.Path(tmp)
    topology, anns, rov, output = [root / n for n in ('topology.txt', 'anns.csv', 'rov.csv', 'output.csv')]
    topology.write_text('1|2|-1\n1|3|-1\n')
    anns.write_text('seed_asn,prefix,rov_invalid\n2,192.0.2.0/24,False\n')
    rov.write_text('')
    args = [str(exe), str(topology), str(anns), str(rov), str(output)]
    subprocess.run(args, check=True)
    with output.open() as f:
        rows = {int(r['asn']): r['as_path'] for r in csv.DictReader(f)}
    assert rows == {1: '(1, 2)', 2: '(2,)', 3: '(3, 1, 2)'}, rows
    assert subprocess.run([str(exe)], capture_output=True).returncode != 0
    assert subprocess.run([str(exe), str(root/'missing'), *args[2:]], capture_output=True).returncode != 0
    assert subprocess.run([*args[:4], str(topology)], capture_output=True).returncode != 0
    topology.write_text('1|2|-1\n2|1|-1\n')
    assert subprocess.run(args, capture_output=True).returncode != 0
