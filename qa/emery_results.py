"""Summarize timed Emery runs. Pass the base directory, then an export directory."""
from pathlib import Path
import re,sys,hashlib,json,zipfile,csv,statistics
base=Path(sys.argv[1]).resolve()
out=Path(sys.argv[2]).resolve()
out.mkdir(parents=True,exist_ok=True)
src=Path(__file__).resolve().parents[1]
def arm(name):return base.with_name(base.name+'-'+name)
rel=arm('release')
host=base/'ordinary'
def table(name,rows):
 with (out/(name+'.csv')).open('w',newline='') as f:
  w=csv.DictWriter(f,fieldnames=list(rows[0]))
  w.writeheader();w.writerows(rows)
def digest(b):return hashlib.sha256(b).hexdigest()
pbw=src/'PokePebble-Survivor-4.1.0.pbw'
assert digest(pbw.read_bytes())=='0f7b6904ac16a171211117d5d32f36f7bb2d18a3917d0d60a2f173ab9283d59d'
with zipfile.ZipFile(pbw) as z:ref=digest(z.read('emery/app_resources.pbpack'))
def entries(folder,token):
 for line in (folder/'emu.log').read_text().splitlines():
  if '> '+token+' ' in line:
   yield (float(line.split()[0]),*map(int,line.split('> '+token+' ')[1].split()))
def audit(folder,final=False,partial=False):
 def one(t):return list(entries(folder,t))
 start=one('BEGIN')
 assert len(start)==1 and start[0][1:3]==(100,114)
 stats=one('STAT')
 gaps=one('GAPS')
 end=one('FINISH')
 group=one('GROUP')
 pose=one('POSE')
 images=one('IMAGE')
 release=one('RELEASE')
 assert len(stats)>1
 if not partial:
  assert len(end)==1 and len(pose)==1 and not end[0][5]
  assert end[0][1]==stats[-1][1] and sum(pose[0][1:4])==end[0][1]
  assert len(gaps)==len(stats) and all(x[1]==y[1] for x,y in zip(stats,gaps))
  assert all(r[1]==r[3]==r[4] and not r[7] for r in stats)
  assert gaps[-1][6]==0 and gaps[-1][9]>0 and gaps[-1][10]>0 and gaps[-1][11]>0
  if not group:assert end[0][3:5]==(65535,65535)
  if final:
   assert stats[-1][0]>=1800 and pose[0][7:10]==(65535,65535,65535)
  else:
   assert [v[1] for v in images]==[1]+list(range(100,stats[-1][1]+1,100))
   assert all(v[1]==v[2] for v in images)
  if group:assert all(v[4]==10 for v in group)
  if folder.name=='pressure':assert release[0][2]>=start[0][3]+release[0][1] and start[0][3]<=4096
 # Timing is measured by the host monitor. The virtual RTC is also logged
 # for diagnostics. Use only its subsecond component within one draw call.
 frames=stats[-1][1]
 elapsed=stats[-1][0]
 build=(folder/'build.log').read_text()
 ram=int(re.search(r'Total footprint in RAM:\s+(\d+)',build)[1])
 avail=int(re.search(r'Free RAM available \(heap\):\s+(\d+)',build)[1])
 assert ram+avail==131072
 with zipfile.ZipFile(folder/'bench.pbw') as z:assert digest(z.read('emery/app_resources.pbpack'))==ref
 summary=dict(name=folder.name,wall_s=elapsed,frames=frames,updates_s=round(frames/elapsed,3),draw_ms=round(stats[-1][10]/frames,2),max_draw_ms=max(r[11] for r in stats),game_ms=round(stats[-1][8]/frames,2),heap_at_start=start[0][3],heap_min=stats[-1][5],heap_last=stats[-1][6],ram_build=ram,heap_build=avail,frames_with_full_slots=stats[-1][4],flags=stats[-1][7],casts=gaps[-1][7],mask=gaps[-1][8],sounds=gaps[-1][9],single=gaps[-1][10],double=gaps[-1][11],intervals_over_150ms=gaps[-1][4])
 rows=[]
 last_time=last_draw=last_n=0
 for i,s in enumerate(stats):
  if s[1]==1:continue
  n=s[1]-last_n
  assert n==100
  row={'name':folder.name,'tick':s[1],'host_s':s[0],'updates_s':round(n/(s[0]-last_time),3),'mean_draw_ms':round((s[10]-last_draw)/n,2),'peak_draw_ms':s[11],'heap_free':s[6],'flags':s[7]}
  last_draw,last_time,last_n=s[10],s[0],s[1]
  if group:
   assert s[1]==group[i][1]
   row.update(shown=group[i][2],orientation=group[i][3],battery=group[i][4])
  rows.append(row)
 return dict(metrics=summary,hashes=[r[1:] for r in images],samples=rows,pose=pose,release=release)
def runsummary():
 modes=[]
 for f in sorted(host.glob('mode-*.log')):
  lines=f.read_text().splitlines()
  assert len(lines)>=31 and lines[-1].startswith('END ') and not any(x in f.read_text() for x in ['AddressSanitizer','INVALID','runtime error','Assertion'])
  name=lines[0].split('mode=')[1].split(' epoch=')[0]
  pairs=dict(x.split('=') for x in lines[-1].split()[1:])
  assert int(pairs['ticks'])==18000 and int(pairs['ms'])>=1799990 and int(pairs['invalid'])==0
  modes.append(dict(name=name,**pairs))
 assert len(modes)==13
 table('Modes',modes)
 return modes
def render():
 data={}
 for k in ('control','cache32','cache','cache96','blit','both','pressure','density','density_blit','soak'):
  p=(arm('size') if k in ('cache32','cache96') else arm('diag') if k in ['control','cache','blit','both','pressure'] else arm('density') if k.startswith('density') else base)/k
  data[k]=audit(p,k=='soak')
  print(k,data[k]['metrics'])
 assert data['control']['metrics']['frames']==1200
 assert data['density']['metrics']['frames']==2100
 for k in ['cache32','cache','cache96','blit','both','pressure','density_blit']:
  ref='density' if k.startswith('density') else 'control'
  data[k]['match']=data[k]['hashes']==data[ref]['hashes']
  print(k,'matches',ref,data[k]['match'])
 table('Emulator',[r['metrics'] for r in data.values()])
 table('Crowded-scene',data['soak']['samples'])
 table('Opponent-count',data['density']['samples']+data['density_blit']['samples'])
 return data
if __name__=='__main__':
 data=render()
 modes=runsummary()
 (out/'Measurements.json').write_text(json.dumps(dict(data=data,modes=modes),indent=1))
