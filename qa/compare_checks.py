"""Compare 900k focused scenarios by case ID, independent of run order."""
from pathlib import Path
from collections import Counter
import csv,gzip,sys,struct
old,new=map(Path,sys.argv[1:3])
size=900000
record=struct.Struct('<IBBiH')
index=bytearray(size*record.size)
def visit(base,baseline):
    seen=bytearray(size)
    for line in gzip.open(base/'checks.csv.gz','rt'):
        if line.startswith('id,'):continue
        k,s,seed,mode,v,actual,expected,err=map(int,line.split(','))
        assert 0<=k<size and k//90000==s and not seen[k]
        seen[k]=1
        if baseline:record.pack_into(index,k*record.size,seed,mode,s,v,err)
        else:
            a,b,c,d,e=record.unpack_from(index,k*record.size)
            assert (a,b,c,d)==(seed,mode,s,v),(k,a,b,c,d,seed,mode,s,v)
            yield s,e,err
    assert all(seen)
for _ in visit(old,True):pass
results=Counter(visit(new,False))
names=['Damage and types','Level-ups and boons','Specials','Panel pursuit','Daily determinism','Temporary Rifts','Projectile targets','Rival spawns','Enemy fire and cover','Mode transitions']
with (new/'paired-checks.csv').open('w',newline='') as f:
    w=csv.writer(f)
    w.writerow(['suite','name','matched','flags40','flags41','resolved','introduced'])
    for i,name in enumerate(names):
        group=[(x,y,n) for (s,x,y),n in results.items() if s==i]
        assert sum(n for x,y,n in group)==90000
        w.writerow([i,name,90000,sum(n for x,y,n in group if x),sum(n for x,y,n in group if y),
                    sum(n for x,y,n in group if x and not y),sum(n for x,y,n in group if y and not x)])
print('Case ID, suite, seed, mode and variant matched',sum(results.values()))
print('Flags by suite and code, 4.0 to 4.1',results)
