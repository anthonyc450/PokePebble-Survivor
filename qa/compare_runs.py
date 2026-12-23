"""Compare the matched simulation rows from 4.0 and 4.1 by ID."""
import csv, gzip, sys, statistics, json
from collections import Counter, defaultdict, namedtuple
from pathlib import Path
old,new=map(Path,sys.argv[1:3])
modes=['Quick Play','Classic','Endless','Daily Challenge','Mega','Cave','Amber Ebb','Shore Expedition','Legendary Rift','Judgment','Fusion','Training','Random']
policies=['Stationary','Patrol','Dodge','Dodge + specials']
elements=['Fire','Grass','Water','Electric']
def read(base):
    with gzip.open(base/'runs.csv.gz','rt') as f:
        reader=csv.reader(f)
        record=namedtuple('Match',next(reader))
        data=sorted((record(*map(int,x)) for x in reader),key=lambda x:x.id)
    assert len(data)==100000 and all(r.id==i for i,r in enumerate(data))
    assert all(r.won+r.lost==1 or r.ticks==3000 for r in data)
    assert len({r.map for r in data})==31 and len({r.partner for r in data})==25
    return data
a,b=read(old),read(new)
assert a[0]._fields==b[0]._fields and a[0]._fields[9]=='hard'
assert all(r[:10]==s[:10] for r,s in zip(a,b))
assert all(len({r.seed for r in b[i:i+4]})==1 for i in range(0,100000,4))
def outcomes(data):
    return dict(ticks=sum(r.ticks for r in data),won=sum(r.won for r in data),
                lost=sum(r.lost for r in data),capped=sum(not (r.won or r.lost) for r in data),
                flags=sum(bool(r.errors) for r in data))
def judgment(data):
    groups=defaultdict(set)
    for r in data:
        if r.mode==9:groups[(r.seed,r.policy,r.partner)].add((r.ticks,r.won,r.lost,r.level,r.lv5,r.lv10,r.wave,r.kills,r.hits,r.hp,r.maxhp,r.casts))
    assert len(groups)==500
    return dict(Counter(map(len,groups.values())))
def pct(n,count):return round(100*n/count,3) if count else None
def median(items):
    t=list(items)
    return statistics.median(t)/10 if t else None
def stats(data):
    n=len(data);won=sum(r.won for r in data);lost=sum(r.lost for r in data)
    final=sum(bool(r.final) for r in data)
    return dict(wins=won,losses=lost,capped=n-won-lost,win_pct=pct(won,n),
        time_s=median(r.ticks for r in data),lv5_pct=pct(sum(bool(r.lv5) for r in data),n),
        lv10_pct=pct(sum(bool(r.lv10) for r in data),n),lv5_s=median(r.lv5 for r in data if r.lv5),
        lv10_s=median(r.lv10 for r in data if r.lv10),at60_pct=pct(sum(r.ticks>=600 for r in data),n),
        final=final,final_kills=sum(r.won for r in data if r.final),
        final_clear_pct=pct(sum(r.won for r in data if r.final),final),
        final_win_s=median(r.ticks-r.final for r in data if r.final and r.won),
        changed_tier=sum(r.end_hard!=r.hard for r in data))
def write(file,rows):
    with (new/file).open('w',newline='') as f:
        out=csv.DictWriter(f,fieldnames=list(rows[0]))
        out.writeheader();out.writerows(rows)
def table(file,choose,select=lambda r:True):
    groups=defaultdict(list)
    for r in a:
        if select(r):
            for labels in choose(r):groups[tuple(labels.items())].append(r.id)
    rows=[]
    for key,keys in groups.items():
        x,y=[a[k] for k in keys],[b[k] for k in keys]
        s,t=stats(x),stats(y)
        row=dict(key);row['n']=len(keys)
        for k in s:row[k+'_40']=s[k];row[k+'_41']=t[k]
        row['win_change_pp']=round(t['win_pct']-s['win_pct'],3)
        row['new_wins']=sum(not r.won and q.won for r,q in zip(x,y))
        row['lost_wins']=sum(r.won and not q.won for r,q in zip(x,y))
        assert row['new_wins']-row['lost_wins']==t['wins']-s['wins']
        rows.append(row)
    write(file,rows)
    return rows
def labels(r):
    for tier in ['All',str(r.hard)]:
        yield dict(mode=modes[r.mode],policy=policies[r.policy],tier=tier)
def by_type(r):
    for tier in ['All',str(r.hard)]:
        yield dict(element=elements[r.element],policy=policies[r.policy],tier=tier)
m=table('comparison.csv',labels)
e=table('starter-types.csv',by_type,lambda r:r.mode==0)
assert sum(r['n'] for r in m if r['tier']=='All')==100000
table('starters.csv',lambda r:[dict(partner=r.partner,tier=r.hard)],lambda r:r.mode==0 and r.policy==3)
table('arenas.csv',lambda r:[dict(map=r.map,tier=r.hard)],lambda r:r.mode==0 and r.policy==3)
def replay(file,runs):
    with file.open() as f: rows=list(csv.DictReader(f))
    keys=set()
    for row in rows:
        i=int(row['id']);r=runs[i];keys.add(i)
        assert r.policy==3 and r.mode==0 and (r.partner,r.hard,r.ticks,r.level,r.won)==tuple(int(row[k]) for k in ['partner','tier','ticks','level','win'])
    assert len(keys)==len(rows)==1200
    return keys,dict(runs_with_misdirected_hits=sum(int(row['wrong_hits'])>0 for row in rows),
                     wrong_hits=sum(int(row['wrong_hits']) for row in rows))
ka,ra=replay(old/'baseline-1200.csv',a)
kb,rb=replay(new/'release41-1200.csv',b)
assert ka==kb
def facts(rows,re):
    return dict(outcomes=outcomes(rows),judgment=judgment(rows),projectiles=re)
report=dict(v40=facts(a,ra),v41=facts(b,rb))
print(json.dumps(report,indent=2))
print('Mode, tier, runs, win rates, medians, level 5 rates, level 10 rates, final clear rates')
for row in m:
    if row['policy']!=policies[3] or row['mode'] not in (modes[0],modes[8],modes[9]):continue
    print(row['mode'],row['tier'],row['n'],*[row[k+'_'+v] for k in ('win_pct','time_s','lv5_pct','lv10_pct','final_clear_pct') for v in ('40','41')])
for row in e:
    if row['element']=='Water' and row['policy']==policies[3]:print('Water',row['tier'],row['n'],row['win_pct_40'],row['win_pct_41'])
with (new/'paired-checks.csv').open() as f:checks=list(csv.DictReader(f))
assert sum(int(r['matched']) for r in checks)==900000
report.update(checks=checks,modes=m,elements=e)
(new/'comparison.json').write_text(json.dumps(report,ensure_ascii=False,separators=(',',':')))
print('Verified 1,000,000 case pairs, including all 100,000 match IDs and starting configurations.')
