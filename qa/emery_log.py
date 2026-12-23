"""Run the separate test app on a private virtual watch, recording host monotonic time."""
from pathlib import Path
import json,time,sys,os,subprocess,socket,signal
base=Path(os.environ['XDG_DATA_HOME']).parent
assert base.name.startswith('pps-bench-410')
run=Path(sys.argv[1]).resolve()
assert run.parent==base and (run/'bench.pbw').is_file()
p=Path.home()/'.local/bin/pebble'
def port():
 conf=json.loads((Path(os.environ['TMPDIR'])/'pb-emulator.json').read_text())
 d=conf['emery']['4.44']['qemu']
 cmd=Path('/proc/%d/cmdline'%d['pid']).read_bytes()
 assert bytes(str(base)+'/', 'utf-8') in cmd and b'pebble-emery' in cmd
 return d['monitor']
def sample(tag):
 with socket.create_connection(('127.0.0.1',port()),timeout=4) as s:
  def wait():
   buf=b''
   while not buf.endswith(b'(qemu) '):
    b=s.recv(8192)
    if not b:raise EOFError
    buf+=b
  wait()
  s.sendall(('screendump '+str(run/(tag+'.ppm'))+'\n').encode())
  wait()
with (run/'emu.log').open('w',buffering=1) as f:
 with subprocess.Popen([str(p),'install','--logs','--emulator','emery','bench.pbw'],cwd=run,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True) as proc:
  start=time.monotonic()
  try:
   for line in proc.stdout:
    if '> BEGIN ' in line:start=time.monotonic()
    dt=time.monotonic()-start
    print('%.3f'%dt,line.rstrip(),file=f)
    if '> STAT ' in line:
     tick=int(line.split('> STAT ')[1].split()[0])
     if tick in (100,700,1300,3600,6000,7500):
      try:sample('frame-%05d'%tick)
      except Exception as e:print('Screen capture failed',e,file=f)
    if '> FINISH ' in line:
     print(line,dt,flush=True)
     break
    if '> STOP ' in line:raise RuntimeError(line)
   else:raise RuntimeError('Logger exited early')
  finally:
   if proc.poll() is None:proc.send_signal(signal.SIGINT)
