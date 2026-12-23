"""Exercise the untouched 4.1 installer with QEMU buttons, gravity and battery levels.
Use a private SDK data path & TMPDIR. Never guess a user's QEMU connection."""
import hashlib,json,os,shutil,socket,subprocess,sys,time,csv,tempfile,statistics
from pathlib import Path
base=Path(os.environ['XDG_DATA_HOME']).parent
assert base.name.startswith('pps-bench-410-')
tmp=Path(os.environ['TMPDIR'])
assert tmp.parent==base
out=base/sys.argv[1];(out/'build').mkdir(parents=True,exist_ok=True)
root=Path(__file__).resolve().parents[1]
pbw=root/'PokePebble-Survivor-4.1.0.pbw'
assert hashlib.sha256(pbw.read_bytes()).hexdigest()=='0f7b6904ac16a171211117d5d32f36f7bb2d18a3917d0d60a2f173ab9283d59d'
# Keep the original capture helpers' build folders isolated, too.
for file in ['capture.py','rotate_emulator.py']:
 (out/'qa').mkdir(exist_ok=True)
 shutil.copyfile(root/'qa'/file,out/'qa'/file)
sys.path.insert(0,str(out/'qa'))
from capture import command,screen,png,pebble
import rotate_emulator as rot
def port():
 info=json.loads((tmp/'pb-emulator.json').read_text())['emery']['4.44']['qemu']
 cmd=Path('/proc/%d/cmdline'%info['pid']).read_bytes()
 assert bytes(str(base)+'/', 'utf-8') in cmd and b'pebble-emery' in cmd
 return info['monitor']
def sdk(cmd,*args,**kw):
 if cmd=='install':args=(str(pbw),)
 r=subprocess.run([str(pebble),cmd,'--emulator','emery',*args],check=True,timeout=55,cwd=out,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 if cmd=='install':assert 'succeeded' in r.stdout.lower(), r.stdout
rot.monitor_port=port
rot.sdk=sdk
def connect():
 s=socket.create_connection(('127.0.0.1',port()),timeout=5)
 command(s)
 return s
def key(s,name,n=1,ms=80):
 for _ in range(n):
  command(s,'sendkey '+name+' '+str(ms))
  time.sleep(ms/1000+.35)
def snap(s,label=''):
 pic=screen(s,out/'screen.ppm')
 if label:png(out/(label+'.png'),pic)
 return pic
def sample(s,label,secs):
 prev=None;changed=[];times=[];bright=[]
 start=time.monotonic()
 with (out/(label+'.csv')).open('w') as f:
  w=csv.writer(f);w.writerow(['host_s','changed','max_channel','screen_hash'])
  while True:
   t=time.monotonic()
   p=snap(s)
   now=time.monotonic()-start
   times.append(now);bright.append(max(p))
   if p!=prev:changed.append(now)
   w.writerow([round(now,4),int(p!=prev),bright[-1],hashlib.sha256(p).hexdigest()[:16]])
   prev=p
   if now>=secs:break
   time.sleep(max(0,.032-(time.monotonic()-t)))
 assert len(changed)>2
 print(label,'secs',round(times[-1],3),'samples',len(times),'changes',len(changed)-1,'changes/sec',round((len(changed)-1)/times[-1],3),'longest gap ms',round(max(b-a for a,b in zip(changed,changed[1:]+[times[-1]]))*1000),'brightness range',min(bright),max(bright),flush=True)
 return len(changed)
def set_battery(n):
 sdk('emu-battery','--percent',str(n))
 time.sleep(2)
 print('Emulated battery setting sent:',n,flush=True)
def launch(s,mode,side):
 prefix='mode-%02d-'%mode
 key(s,'down',mode%4);key(s,'right')
 key(s,'down' if mode<=6 else 'up',min(mode,13-mode));key(s,'right')
 if rot.sideways_menu(snap(s))!=side:key(s,'down')
 key(s,'right')
 assert rot.sideways_menu(snap(s,prefix+'region'))==side,'wear orientation'
 if mode not in {3,5,6,7,8,9,12}:key(s,'right')
 if mode in {1,4,6,7,8,10,12}:key(s,'right')
 if mode!=3:key(s,'right')
 snap(s,prefix+'ready')
 key(s,'right')
 time.sleep(.42)
 a=snap(s,prefix+'live')
 assert max(a)>0
 sample(s,prefix+'play',3.1)
 key(s,'left')
 b=snap(s,prefix+'paused')
 time.sleep(.50)
 assert b==snap(s) and a!=b, 'pause'
 key(s,'right')
 key(s,'up',1,400)
 key(s,'down')
 c=snap(s,prefix+'resumed')
 assert c!=b
 if mode==9:
  # Standalone Judgment awards one XP/s. The test crosses its first
  # mandatory level-up after resuming. Inspect and accept the upgrade.
  time.sleep(1)
  before=snap(s,prefix+'level')
  key(s,'right')
  assert rot.palette(snap(s,prefix+'details'))!=rot.palette(before)
  key(s,'right')
  assert rot.palette(snap(s,prefix+'accepted'))!=rot.palette(before)
 key(s,'left')
 assert rot.palette(b)==rot.palette(snap(s,prefix+'paused-again')), 'repeat pause after resume'
 print('Launch, wear, play, pause, resume, hold, tap and repeat pause passed',mode,flush=True)
def restart(mode):
 sdk('install');time.sleep(1.7)
 with connect() as s:launch(s,mode,bool(mode%2))
def daylight():
 sdk('install');time.sleep(1.7)
 with connect() as s:
  key(s,'right');key(s,'up',4);key(s,'right')
  if rot.sideways_menu(snap(s)):key(s,'down')
  key(s,'right',3)
  snap(s,'judgment');sample(s,'judgment-idle',28)
  a=snap(s,'judgment-after')
  key(s,'right',2)
  time.sleep(.35)
  assert rot.palette(a)!=rot.palette(snap(s,'judgment-return'))
  key(s,'left')
  pause=snap(s,'judgment-pause')
  time.sleep(.5)
  assert rot.palette(pause)==rot.palette(snap(s))
  print('Idle level screen accepted upgrade and gameplay paused again',flush=True)
def cycles(count):
 sdk('install');time.sleep(1.7)
 with connect() as s:
  expected=None
  for k in range(count):
   key(s,'right',2)
   if rot.sideways_menu(snap(s)):key(s,'down')
   key(s,'right',4)
   time.sleep(.4)
   key(s,'down' if k%2 else 'up',ms=400 if k%3==0 else 80)
   a=snap(s)
   time.sleep(.42)
   b=snap(s)
   assert a!=b and min(max(a),max(b))>0, ('no gameplay activity',k)
   key(s,'left')
   pause=rot.palette(snap(s,'cycle-pause-%02d'%k if k in (0,count-1) else ''))
   if expected is None:expected=pause
   assert pause==expected, ('unexpected pause',k)
   key(s,'left')
   assert rot.palette(snap(s))!=expected
   print('Round restart passed',k+1,flush=True)
  print('Same-process starter selection to gameplay to pause to roster',count,flush=True)
def tilt():
 rot.run()
 print('Original release tilt/hold suite finished',flush=True)
if __name__=='__main__':
 for a in sys.argv[2:]:
  print('Testing',a,time.strftime('%H:%M:%S'),flush=True)
  if a=='tilt':tilt()
  elif a.startswith('cycles'):cycles(int(a[6:]))
  elif a=='idle':daylight()
  elif a.startswith('battery'):set_battery(int(a[7:]))
  else:restart(int(a))
