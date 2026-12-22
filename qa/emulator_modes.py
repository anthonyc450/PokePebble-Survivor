"""Exercise the release installer on virtual Time 2 hardware in all 13 modes."""
from capture import root,pebble,monitor_port,command,screen,png
from rotate_emulator import sideways_menu
from pathlib import Path
import subprocess,socket,sys,tempfile,time

out=root/'build'/'mode-screens-39'
out.mkdir(exist_ok=True)
locked={3,5,6,7,8,9,12}
rifts={1,4,6,7,8,10,12}
def run(mode,exercise=None):
    subprocess.run([str(pebble),'install','--emulator','emery'],check=True,timeout=45,cwd=root,stdout=subprocess.DEVNULL)
    time.sleep(1.5)
    with socket.create_connection(('127.0.0.1',monitor_port()),timeout=5) as s,tempfile.TemporaryDirectory() as d:
        command(s)
        def key(name,count=1):
            for _ in range(count):
                command(s,'sendkey '+name+' 80')
                time.sleep(.33)
        def choose(n,size):
            if n>size//2:key('up',size-n)
            else:key('down',n)
        def snap(label=None):
            pixels=screen(s,Path(d)/'screen.ppm')
            if label:png(out/f'{mode:02}-{label}.png',pixels)
            return pixels
        choose(mode%4,7)
        key('right')
        choose(mode,13)
        key('right')
        # The previous run can leave Off Wrist selected across app restarts.
        if sideways_menu(snap())!=bool(mode%2):key('down')
        snap('wear')
        key('right')
        assert sideways_menu(snap())==bool(mode%2), 'Wrong initial wear orientation'
        if mode not in locked:
            region={0:0,1:1,2:3,4:4,10:5,11:8}[mode]
            choose(region,13)
            key('right')
        if mode in rifts:
            if mode==8:key('down',1)
            key('right')
        if mode!=3:key('right')
        time.sleep(.3)
        snap('setup')
        key('right')
        time.sleep(.8)
        snap('start')
        time.sleep(2.3)
        snap('play')
        key('left')
        time.sleep(.28)
        snap('pause')
        print('Recorded mode',mode,flush=True)
        if exercise:exercise(mode,key,snap)
if __name__=='__main__':
    for m in (map(int,sys.argv[1:]) if len(sys.argv)>1 else range(13)):run(m)
