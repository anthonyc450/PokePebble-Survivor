"""Summarize the million-case suite using only Python's standard library."""
import csv, gzip, sys, statistics, hashlib
from collections import Counter, defaultdict, namedtuple
from pathlib import Path
base=Path(sys.argv[1])
modes=['Quick Play','Classic','Endless','Daily Challenge','Mega','Cave','Amber Ebb','Shore Expedition','Legendary Rift','Judgment','Fusion','Training','Random']
suites=['Damage and types','Level-ups and boons','Specials','Panel pursuit','Daily determinism','Temporary Rifts','Projectile targets','Rival spawns','Enemy fire and cover','Mode transitions']
policies=['Stationary','Patrol','Dodge','Dodge + specials']
elements=['Fire','Grass','Water','Electric']
def save(name,fields,rows):
    with (base/name).open('w',newline='') as f:
        w=csv.writer(f);w.writerow(fields);w.writerows(rows)
def rows(name,total):
    seen=bytearray(total)
    with gzip.open(base/(name+'.csv.gz'),'rt') as f:
        data=csv.reader(f)
        row=namedtuple('Record',next(data))
        for line in data:
            entry=row(*map(int,line))
            assert 0<=entry.id<total and seen[entry.id]==0
            seen[entry.id]=1
            yield entry
    assert all(seen)
def suite(name):
    counts=Counter()
    for r in rows(name,900000):
        assert r.id//90000==r.suite
        counts[(r.suite,r.errors)]+=1
    return counts
a=suite('checks')
b=suite('candidate/checks') if (base/'candidate/checks.csv.gz').exists() else None
checks=[[i,s,90000,a[(i,0)],90000-a[(i,0)],90000-b[(i,0)] if b else ''] for i,s in enumerate(suites)]
save('checks-summary.csv',['suite','name','total','passed','flagged','candidate_flagged'],checks)
runs=sorted(rows('runs',100000),key=lambda r:r.id)
assert len(runs)==100000 and all(r.id%4==r.policy for r in runs)
for i in range(0,len(runs),4):
    assert len({(r.partner,r.map,r.seed,r.hard,r.mode) for r in runs[i:i+4]})==1
def rate(n,d):
    return round(100*n/d,2) if d else ''
def med(nums):
    vals=list(nums)
    return round(statistics.median(vals)/10,2) if vals else ''
def summary(group):
    n=len(group);won=sum(r.won for r in group);lost=sum(r.lost for r in group)
    final=sum(bool(r.final) for r in group)
    return [n,won,lost,n-won-lost,rate(won,n),med(r.ticks for r in group),
        rate(sum(r.ticks>=600 for r in group),n),rate(sum(r.level>=5 for r in group),n),
        rate(sum(r.level>=10 for r in group),n),med(r.lv2 for r in group if r.lv2),
        med(r.lv5 for r in group if r.lv5),med(r.lv10 for r in group if r.lv10),final,rate(final,n),
        rate(sum(r.won for r in group if r.final),final),
        sum(r.hard!=r.end_hard for r in group),sum(bool(r.errors) for r in group)]
fields='n wins losses capped win_pct median_end_seconds reached_60s_pct lv5_pct lv10_pct median_lv2_seconds median_lv5_seconds median_lv10_seconds final_reached final_reached_pct final_win_pct tier_changed rule_flags'.split()
def groupby(name,by,data,keys):
    groups=defaultdict(list)
    for r in data:groups[by(r)].append(r)
    save(name,keys+fields,[list(k)+summary(groups[k]) for k in sorted(groups)])
groupby('modes.csv',lambda r:(modes[r.mode],policies[r.policy]),runs,['mode','policy'])
groupby('tiers.csv',lambda r:(modes[r.mode],r.hard,policies[r.policy]),runs,['mode','tier','policy'])
quick=[r for r in runs if r.mode==0];rift=[r for r in runs if r.mode==8]
groupby('quick-elements.csv',lambda r:(policies[r.policy],elements[r.element]),quick,['policy','starter_type'])
groupby('quick-starters.csv',lambda r:(r.partner,policies[r.policy]),quick,['starter_index','policy'])
groupby('quick-arenas.csv',lambda r:(r.map,policies[r.policy]),quick,['arena_index','policy'])
def versus(r):
    if r.type not in (1,2,3) or r.element==3:return 'Neutral'
    enemy=[-1,0,2,1][r.type]
    if enemy==r.element:return 'Neutral'
    return 'Advantage' if (r.element+1)%3==enemy else 'Disadvantage'
groupby('rift-elements.csv',lambda r:(policies[r.policy],versus(r)),rift,['policy','starter_matchup'])
groupby('rift-tiers.csv',lambda r:(r.hard,policies[r.policy]),rift,['tier','policy'])
assert all((r.won+r.lost)==1 or r.ticks==3000 for r in runs)
print('Match rows',len(runs),'ticks',sum(r.ticks for r in runs),'rule flags',Counter(r.errors for r in runs))
print('All results',Counter('win' if r.won else 'loss' if r.lost else 'cap' for r in runs))
print('Focused flags',sum(row[4] for row in checks))
print('Quick win rate by tier and policy')
for i in range(4):
    print(i,[summary([r for r in quick if r.hard==i and r.policy==p])[4] for p in range(4)])
for label,arr in [('Quick',quick),('Rift',rift)]:
    print(label,'dodge with specials',summary([r for r in arr if r.policy==3]))
    print(label,'final vs threshold or death levels',Counter((r.won,r.level) for r in arr if r.policy==3).most_common(8))
print('Quick by element',[(e,summary([r for r in quick if r.policy==3 and r.element==e])[4]) for e in range(4)])
print('Rift by type',[(e,summary([r for r in rift if r.policy==3 and versus(r)==e])[4]) for e in ('Advantage','Neutral','Disadvantage')])
print('Distinct IDs verified',len(runs)+sum(a.values()))
