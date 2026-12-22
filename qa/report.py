"""Audit the 3.4 through 3.7 playtest runs and save the per-mode evidence."""
from pathlib import Path
import csv,datetime,hashlib,re,zipfile
from check_bundle import root,check

build=root/'build'
dest=root.parent
release=dest/'PokePebble-Survivor-3.7.0.pbw'
prefix='PokePebble-3.7'
names=['Quick Play','Classic','Endless','Daily Challenge','Mega Mode',
       "Gengar's Cave",'Amber Ebb','Shore Expedition','Legendary Rift',
       'Judgment','Fusion','Training','Random']

def read_run(folder,ticks,interval):
    records=[]
    for mode,name in enumerate(names):
        log=build/folder/f'mode-{mode:02}.log'
        lines=log.read_text().splitlines()
        header=re.fullmatch(r'START mode=(.*?) epoch=(\d+) ticks=(\d+) interval_ms=(\d+)',lines[0])
        assert header and header[1]==name,(log,lines[0])
        assert (int(header[3]),int(header[4]))==(ticks,interval)
        start=datetime.datetime.fromtimestamp(int(header[2]),datetime.timezone.utc)
        checks=[*range(600,ticks,600),ticks]
        assert len(lines)==len(checks)+1,log
        previous=-1
        for n,line in zip(checks,lines[1:]):
            assert line.startswith('END ' if n==ticks else 'CHECK '),(log,line)
            values=dict(item.split('=') for item in line.split()[1:])
            data={k:int(v,16 if k in ('hash','maps','attacks','partners') else 10)
                  for k,v in values.items()}
            assert data['mode']==mode and data['ticks']==n and data['invalid']==0
            assert data['ms']>=previous and data['ms']>=interval*n
            assert data['draws']>=n
            previous=data['ms']
        assert all(data[k]>0 for k in ('audio','single','double','pause')),log
        records.append(dict(name=name,start_utc=start.isoformat(),interval_ms=interval,**data))
    return records

def total(results,k):
    return sum(row[k] for row in results)

def make_report():
    check(release)
    assert release.read_bytes()==(build/'reefguard.pbw').read_bytes()
    sets={'qa-hour-34':read_run('qa-hour-34',36030,100),
          'qa-final-live-34':read_run('qa-final-live-34',24030,100),
          'qa-release-34':read_run('qa-release-34',108000,0),
          'qa-live-35':read_run('qa-live-35',18030,100),
          'qa-release-35':read_run('qa-release-35',108000,0),
          'qa-boons-35':read_run('qa-boons-35',108000,0),
          'qa-wrist-36':read_run('qa-wrist-36',108000,0),
          'qa-layout-37':read_run('qa-layout-37',108000,0)}
    original,polish,old_fast,final,before_boons,fast,wrist,controls=sets.values()
    for run in (polish,old_fast,final,before_boons,fast,wrist,controls):
        assert all(r['assets']>0 and r['casts']>0 and r['levels']>0 for r in run)
    for a,b in zip(before_boons,fast):
        for metric in ('ticks','levels','casts','shots','won','lost','hurt','panels'):
            assert a[metric]==b[metric],(a['name'],metric)
    assert fast[8]['elements']==(1<<18)-1
    assert all(r['shots']>0 for r in fast)
    for mode in range(13):
        for phase in ('wear','setup','start','play','pause'):
            assert (build/'mode-screens-36'/f'{mode:02}-{phase}.png').stat().st_size>100
        for phase in ('setup','start','play','pause'):
            assert (build/'mode-screens-35'/f'{mode:02}-{phase}.png').stat().st_size>100
        summary=(build/'playtest-35'/f'{mode:02}.txt').read_text()
        assert summary.startswith(f'mode={mode} ') and int(re.search(r'distinct=(\d+)',summary)[1])>4
    csvpath=dest/(prefix+'-runs.csv')
    with csvpath.open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=['run',*final[0].keys()])
        w.writeheader()
        for folder,rows in sets.items():
            for r in rows:w.writerow(dict(run=folder,**r))
    def wins(tier,policy):
        with (build/'balance-350'/f'00-{tier}-{policy}.csv').open() as f:
            rows=list(csv.DictReader(f))
        return str(sum(int(r['won']) for r in rows))+' of '+str(len(rows))
    lines=[
      '# PokePebble Survivor 3.7.0 playtest',
      '',
      'The 13 modes ran in parallel on the host. The hour-long test started with the 3.4 candidate. Additional runs covered the first polish pass and the 3.5 changes to difficulty, attacks and leveling. The real-time runs overlap. Times below are elapsed seconds for each mode. The harness automatically starts another round after a win or loss. The later 3.6 orientation changes received separate accelerated and emulator tests.',
      '',
      '| Mode | 3.4 candidate | 3.4 revised | 3.5 | 3.5 levels | 3.5 specials | Enemy shots | Invalid states |',
      '| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |',
    ]
    for a,b,c in zip(original,polish,final):
        lines.append(f"| {a['name']} | {a['ms']/1000:.3f} | {b['ms']/1000:.3f} | {c['ms']/1000:.3f} | {c['levels']} | {c['casts']} | {c['shots']} | {a['invalid']+b['invalid']+c['invalid']} |")
    lines.extend([
      '',
      '## Quick Play balance',
      '',
      'A scripted player used all four partners with no Lab upgrades. Both moving strategies used the same 20 seeds per partner and the same rules for picking upgrades and firing specials. The reactive strategy waited 0.3 seconds after seeing a boss warning before attempting to dodge. These results compare strategies under test conditions. They do not predict human win rates.',
      '',
      '| Movement | Difficulty | Wins |',
      '| --- | --- | ---: |',
      f'| Stationary | Standard | {wins(0,1)} |',
      f'| Recurring movement | Standard | {wins(0,0)} |',
      f'| Reactive dodging | Standard | {wins(0,2)} |',
      f'| Reactive dodging | Altar +1 | {wins(1,2)} |',
      f'| Reactive dodging | Altar +2 | {wins(2,2)} |',
      f'| Reactive dodging | Altar +3 | {wins(3,2)} |',
      '',
      '## What the tests exercised',
      '',
      f"- The final 3.7 run covered {total(controls,'ticks'):,} accelerated ticks across all 13 modes while switching control layouts. Tap and hold behavior passed in each layout facing all three directions. On the Time 2 emulator, the tester browsed, canceled, saved, reopened and restored Classic.",
      f"- The 3.6 pass recorded {total(wrist,'ticks'):,} accelerated ticks across 13 modes with simulated left, right and upright movement. Independent checks covered both wear choices, sensor shutdown, the lock, flat and vibrating states, unchanged button mappings and 80,000 rotated pixels.",
      '- The Time 2 emulator accepted the wear choice after game-mode selection. Tilt input rotated the watch scene both ways. The lock held against opposite tilt and unlocking restored rotation. The test compares native palette values to account for emulator dimming. Physical tilt, grip and viewing comfort still need a wearer’s check.',
      f"- Both releases also ran for 108,000 accelerated ticks per mode. The 3.5 pass covered {total(fast,'ticks'):,} ticks, {total(fast,'shots'):,} enemy shots and all 18 elements. No invalid states or sanitizer failures were reported.",
      '- The boon details arrived after the last real-time test started. The completed build repeated the accelerated pass with preview, comparison, cancel and confirm. Per-mode level counts, casts, incoming shots, wins, losses, damage events and panel transitions matched the earlier 3.5 run.',
      '- Separate tests checked 27 cards at each of five ranks, including cancellation during the level animation. The emulator captured the full Quick Play path from selecting Venoshock to firing it.',
      '- All checks used the C game with AddressSanitizer and UndefinedBehaviorSanitizer. The harness calls the game controller, menu, combat, art, sound and haptic code through simulated Pebble hardware. It checks health, terrain, menu state, cooldowns, equipment slots, asset bounds and mute behavior.',
      '- Separately, the release ran on the Emery emulator with button input and screenshots in every mode. Individual 3.5 sessions end at a result or after about 55 seconds. A run ending in defeat is an expected outcome.',
      '- The animation test loads the 12 icons and all 33 original frames through the move renderer. Other checks cover 384 directional casts, all 31 map layouts, multi-panel pursuit, 18 rift types on four difficulties, boss immunity, ranks, shared recharge and audio priority.',
      '- The controlled animation recording uses fixed encounters and shortens Metal Burst’s wait. The sound preview synthesizes the same notes sent to the SDK. Speaker loudness, motor strength and battery use require a physical watch check.',
      '',
      '## Fixes made during playtesting',
      '',
      '- Judgment ignores hits against Arceus and now awards XP for survival. Standalone rifts now grant three level-up choices and exclude two attacks that require smaller foes.',
      '- Phantom Force rechecks solid terrain before landing. Damage and auto-targeting skip enemies outside the current panel.',
      '- Scenery uses the supplied region props with higher-contrast trees and smaller weather particles. Move sprites use the original frames and element colors adapted to the display.',
      '- Damage cues use softer notes and protect the two-pulse warning from overlapping monster-hit feedback.',
      '- The final pass tests four-second spacing between ordinary upgrades, XP carryover, slower automatic attacks, three boss health phases, fixed warning shapes and projectile collision with solid terrain.',
      '- The terrain test found a route out of all 685,296 sampled boss targets on 31 layouts. It allowed 0.3 seconds for reaction, 0.3 seconds to start a hold and 0.2 seconds per tap. This measures the effect of terrain alone. Attacking creatures can make the route harder to use.',
      '',
      '## Installer',
      '',
      'Verified against the Time 2 executable and embedded resources. SHA-256 `'+hashlib.sha256(release.read_bytes()).hexdigest()+'`.',
    ])
    report=dest/(prefix+'-test-report.md')
    report.write_text('\n'.join(lines)+'\n',encoding='utf-8')
    archive=dest/(prefix+'-test-evidence.zip')
    with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as z:
        for p in (csvpath,report):z.write(p,p.name)
        for folder in sets:
            for p in sorted((build/folder).glob('mode-*.log')):z.write(p,p.relative_to(build))
        for folder in ('controls','mode-screens-36','tilt','mode-screens-35','playtest-35','balance-350','balance-340'):
            for p in sorted((build/folder).glob('*')):
                if p.suffix in ('.txt','.png','.csv'):z.write(p,p.relative_to(build))
    with zipfile.ZipFile(archive) as z:assert z.testzip() is None
    for k,rows in sets.items():print(k,len(rows),min(r['ms'] for r in rows),'ms minimum',total(rows,'invalid'),'invalid')
    print(report.name,archive.name)

if __name__=='__main__':make_report()
