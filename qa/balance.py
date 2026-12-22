"""Compile a fixed-policy player and compare learning and survival by mode."""
import csv,statistics,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

dest=Path('build')/sys.argv[1]
dest.mkdir(exist_ok=True)
exe=dest/'player'
subprocess.run(['gcc','-O3','-DPBL_PLATFORM_EMERY','qa/balance.c','-o',str(exe)],check=True)
def run(case):
    mode,hard,count,idle=case
    path=dest/f'{mode:02}-{hard}-{idle}.csv'
    with path.open('w') as f:
        subprocess.run([str(exe),*map(str,case)],stdout=f,check=True)
    with path.open() as f:rows=list(csv.DictReader(f))
    def mean(k,scale=1):
        vals=[int(r[k])/scale for r in rows if int(r[k])]
        return round(statistics.mean(vals),1) if vals else '-'
    stats=[mode,hard,idle,len(rows),sum(int(r['won']) for r in rows),
           mean('ticks',10),mean('first',10),mean('second',10)]
    for field in ('l30','l60','l180','l300','l600','l1200'):
        stats.append(f"{sum(int(r[field])>0 for r in rows)}/{mean(field)}")
    return ' '.join(map(str,stats))
cases=[(0,0,20,0),(0,0,10,1),(0,1,10,0),(0,2,10,0),(0,3,10,0)]
if len(sys.argv)==2:
    cases.extend((m,0,4,0) for m in range(1,13))
    cases.extend((m,0,4,2) for m in range(1,13))
    cases.extend((0,h,20,2) for h in range(4))
elif sys.argv[2]=='dodge':
    cases.extend((0,h,20,2) for h in range(4))
    cases.extend((m,0,5,2) for m in (1,8,9))
elif sys.argv[2]!='quick':cases=[(int(m),0,4,0) for m in sys.argv[2:]]
with (dest/'summary.txt').open('w') as log,ThreadPoolExecutor(max_workers=5) as pool:
    print('mode tier idle N won seconds Lv2 Lv3 survivors/avg-level at 30 60 180 300 600 1200 seconds',file=log)
    for line in pool.map(run,cases):
        print(line,file=log,flush=True)
        print(line,flush=True)
