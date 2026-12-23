"""Verify ongoing render activity and brightness in the private Emery instance."""
from pathlib import Path
import sys,os,csv,time,json,socket,hashlib
base=Path(os.environ['XDG_DATA_HOME']).parent
assert base.name.startswith('pps-bench-410')
tmp=Path(os.environ['TMPDIR'])
out=base/'soak'
sys.path.insert(0,str(base.with_name(base.name+'-release')/'results'/'qa'))
from capture import command,screen,png
d=json.loads((tmp/'pb-emulator.json').read_text())['emery']['4.44']['qemu']
assert bytes(str(base)+'/', 'utf-8') in Path('/proc/%d/cmdline'%d['pid']).read_bytes()
with (out/'samples.csv').open('w',buffering=1) as f:
 w=csv.writer(f)
 w.writerow(['utc','last_reported_tick','min','max','different_colours','sha256'])
 old=-1
 for _ in range(45):
  lines=(out/'emu.log').read_text().splitlines()
  t=int(next(s.split('> STAT ')[1].split()[0] for s in reversed(lines) if '> STAT ' in s))
  if t!=old:
   with socket.create_connection(('127.0.0.1',d['monitor']),timeout=5) as s:
    command(s)
    data=screen(s,tmp/'check.ppm')
    colors=len(set(zip(data[::3],data[1::3],data[2::3])))
    w.writerow([time.strftime('%H:%M:%S',time.gmtime()),t,min(data),max(data),colors,hashlib.sha256(data).hexdigest()])
    png(out/('screen-%05d.png'%t),data)
    old=t
  if any('> FINISH ' in l or '> STOP ' in l for l in lines):break
  time.sleep(58)
print('Done collecting samples',old)
