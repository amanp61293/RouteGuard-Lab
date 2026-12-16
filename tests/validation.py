import pathlib, subprocess, sys, tempfile, csv
exe = pathlib.Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory() as tmp:
    root = pathlib.Path(tmp)
    topology, anns, rov, output = [root / n for n in ('topology.txt','anns.csv','rov.txt','output.csv')]
    header = 'seed_asn,prefix,rov_invalid\n'
    base = ('1|2|-1\n1|3|0\n3|4|0\n3|5|-1\n', header+'2,192.0.2.0/24,False\n','')
    def run(t,a,r,ok):
        for path, content in zip((topology,anns,rov),(t,a,r)): path.write_text(content)
        output.unlink(missing_ok=True)
        result = subprocess.run([str(exe),str(topology),str(anns),str(rov),str(output)],capture_output=True,text=True)
        assert (result.returncode==0)==ok, result.stderr
        if not ok: assert not output.exists() and 'Error:' in result.stderr, result
        return result
    run(*base,True)
    with output.open() as f: rows={int(r['asn']):r['as_path'] for r in csv.DictReader(f)}
    assert rows=={1:'(1, 2)',2:'(2,)',3:'(3, 1, 2)',5:'(5, 3, 1, 2)'},rows
    for invalid in ('1|2','1|2|9','1|1|0','1x|2|0','1|2|-1\n2|1|-1',''):
        run(invalid,*base[1:],False)
    for invalid in ('bad header\n',header+'2,192.0.2.0/33,False\n',header+'2,999.0.2.0/24,False\n',header+'2,192.0.2.0/24,maybe\n',header+'2,192.0.2.0/24,False\n2,192.0.2.0/24,True\n'):
        run(base[0],invalid,'',False)
    run(*base[:2],'1 junk',False)
    run(base[0],base[1]+base[1].splitlines()[1]+'\n','',True)
    with output.open() as f: assert len(list(csv.DictReader(f)))==4
