"""Launch one independent host process per mode with real monotonic timing."""
from pathlib import Path
import subprocess,sys,time
out=Path(sys.argv[1])
out.mkdir(parents=True,exist_ok=True)
ticks=int(sys.argv[2])
ms=int(sys.argv[3])
binary=out/'watch-test'
subprocess.run(['gcc','-O1','-g','-fno-omit-frame-pointer','-fsanitize=address,undefined','-fno-sanitize-recover=all','-no-pie','-Iqa','qa/soak.c','-o',str(binary)],check=True)
running={}
for mode in range(13):
    with (out/f'mode-{mode:02}.log').open('w') as log:
        running[mode]=subprocess.Popen([str(binary),str(mode),str(ticks),str(ms)],stdout=log,stderr=subprocess.STDOUT)
print('Started',len(running),'modes at',time.strftime('%F %T %Z',time.gmtime()),flush=True)
errors=[]
while running:
    for k,p in list(running.items()):
        if p.poll() is None: continue
        lines=(out/f'mode-{k:02}.log').read_text().splitlines()
        print(k,p.returncode,lines[-1] if lines else 'No output',flush=True)
        if p.returncode:errors.append(k)
        del running[k]
    if running: time.sleep(1)
if errors:sys.exit('Errors in modes '+str(errors))
