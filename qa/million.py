"""Run independent shards and keep one record per scenario for audit and replay."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess,sys,time,gzip,tempfile
dest=Path(sys.argv[1]).resolve()
dest.mkdir(exist_ok=True,parents=True)
jobs=int(sys.argv[2]) if len(sys.argv)>2 else 7
start=time.monotonic()
def execute(kind,size,fields):
    with tempfile.TemporaryDirectory() as tmp:
        exe=Path(tmp)/kind
        subprocess.run(['gcc','-O3','-march=native','-DPBL_PLATFORM_EMERY','qa/million_'+kind+'.c','-o',exe],check=True)
        def part(i):
            return subprocess.check_output([exe,str(i),str(jobs)])
        n=0
        seen=bytearray(size)
        with gzip.open(dest/(kind+'.csv.gz'),'wt',compresslevel=5) as f,ThreadPoolExecutor(jobs) as pool:
            print(fields,file=f)
            work=list(range(jobs))
            for block in pool.map(part,work):
                for row in block.decode().splitlines():
                    key=int(row.split(',',1)[0])
                    assert 0<=key<size and not seen[key] and row.count(',')==fields.count(',')
                    seen[key]=1
                    n+=1
                    print(row,file=f)
                print(kind,n,round(time.monotonic()-start,2),flush=True)
        assert n==size and all(seen)
        print(kind,'complete',n,flush=True)

if len(sys.argv)<4 or sys.argv[3]=='runs':
    execute('runs',100000,'id,mode,policy,seed,day,partner,element,map,type,hard,end_hard,ticks,won,lost,level,lv2,lv5,lv10,wave,final,boss_hp,kills,casts,hits,hp,maxhp,trips,errors')
if len(sys.argv)<4 or sys.argv[3]=='checks':
    execute('checks',900000,'id,suite,seed,mode,variant,observed,expected,errors')
