"""Quantify how often an ordinary Quick Play shot hits a reused slot.
Use source copies and counters only. Never edit the running build."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import csv,shutil,subprocess,tempfile,sys
root=Path.cwd()
out=Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory() as tmp:
 def compare(arm):
    src=root
    test=Path(tmp)/arm
    shutil.copytree(src/'src',test/'src')
    (test/'qa').mkdir()
    shutil.copyfile(root/'qa/balance.c',test/'qa/balance.c')
    game=test/'src/c/game.h'
    text=game.read_text()
    def replace(src,a,b):
        assert src.count(a)==1,a
        return src.replace(a,b)
    text=replace(text,'static Game g;', 'static Game g;\nstatic int wrong[12],reused,wrongHits;')
    text=replace(text,'g.bolts[i]=(Bolt)', 'wrong[i]=0;g.bolts[i]=(Bolt)')
    text=replace(text,'g.m[slot]=(Mob)', 'for(int j=0;j<12;j++)if(g.bolts[j].ttl && g.bolts[j].target==slot){wrong[j]=1;reused++;}\n  g.m[slot]=(Mob)')
    text=replace(text,'strike(b->target,b->power,b->kind);', 'wrongHits+=wrong[i];strike(b->target,b->power,b->kind);')
    game.write_text(text)
    body=(root/'qa/million_runs.c').read_text().split('int main(int argc')[0]
    body=body[:body.index(' printf(')]+''' printf("%d,%d,%d,%d,%d,%d,%d,%d\\n",key,hard,who,n,g.mode==WON,g.level,reused,wrongHits);
}
int main(int argc,char **argv){
 for(int j=atoi(argv[1]);j<1200;j+=3){
   reused=wrongHits=0;memset(wrong,0,sizeof wrong);
   trial((j%100)*4+((j/100)*8+1)*400+3);
 }
 return 0;
}
'''
    (test/'qa/run.c').write_text(body)
    subprocess.run(['gcc','-O3','-DPBL_PLATFORM_EMERY','-march=native','qa/run.c','-o','sim'],check=True,cwd=test)
    return test
 arms=['release41']
 paths=[compare(arm) for arm in arms]
 def run(idx):
    return subprocess.check_output(['nice','-n','10','./sim',str(idx%3)],cwd=paths[idx//3]).decode()
 with ThreadPoolExecutor(4) as pool:
    result=list(pool.map(run,range(3)))
 for i,arm in enumerate(arms):
    with (out/(arm+'-1200.csv')).open('w') as f:
        print('id,tier,partner,ticks,win,level,reused,wrong_hits',file=f)
        f.write(''.join(result[i*3:i*3+3]))
    with (out/(arm+'-1200.csv')).open() as f:r=list(csv.DictReader(f))
    assert len(set(x['id'] for x in r))==1200
    print(arm,[(k,sum(int(x[k])>0 for x in r),sum(int(x[k]) for x in r)) for k in ['reused','wrong_hits','win']])
