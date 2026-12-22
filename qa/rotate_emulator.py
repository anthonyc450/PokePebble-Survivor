"""Exercise the actual installed watch app through the emulator's sensors."""
from capture import pebble,root,monitor_port,command,screen,png
from pathlib import Path
import tempfile,socket,time,subprocess,sys

out=root/'build'/'tilt'
out.mkdir(exist_ok=True)
def palette(frame):
    # QEMU dims the display when the stationary Settings screen idles.
    # Compare all colored pixels at the native two bits per channel.
    brightest=max(frame)
    assert brightest>0
    return bytes(round(channel*3/brightest) for channel in frame)
def half_turn(frame):
    return b''.join(frame[i:i+3] for i in range(len(frame)-3,-1,-3))
def sideways_menu(frame):
    edge=14*200*3
    return frame[:edge]==frame[-edge:]==frame[:3]*(edge//3)
def sdk(*args,cwd=root):
    subprocess.run([str(pebble),args[0],'--emulator','emery',*args[1:]],
                   cwd=cwd,check=True,timeout=55,stdout=subprocess.DEVNULL)
def run():
    folder=root/'build'/'wrist'/'reefguard' if '--stage' in sys.argv else root
    sdk('install',cwd=folder)
    time.sleep(1.8)
    with socket.create_connection(('127.0.0.1',monitor_port()),timeout=5) as s,tempfile.TemporaryDirectory() as tmp:
        command(s)
        def key(name,n=1):
            for _ in range(n):
                command(s,'sendkey '+name+' 80')
                time.sleep(.4)
        def snap(name,direction=0):
            p=screen(s,Path(tmp)/'disp.ppm')
            png(out/(name+'.png'),p)
            if direction:
                # Emit a second image with the same pixels in the order seen
                # when the viewer physically turns the watch on its side.
                data=bytearray()
                for y in range(200):
                    for x in range(228):
                        offset=3*(x*200+199-y if direction>0 else (227-x)*200+y)
                        data.extend(p[offset:offset+3])
                png(out/(name+'-held.png'),data,228,200)
            return p
        def gravity(x,y,z=0):
            path=Path(tmp)/'samples.csv'
            path.write_text(f'{x},{y},{z}\n'*20)
            sdk('emu-accel','custom',str(path))
            time.sleep(1.1)
        def hold(name='select'):
            sdk('emu-button','click',name,'--duration','750')
            time.sleep(.25)
        key('right',2)
        if sideways_menu(snap('initial-prompt')):
            key('down');key('right');key('left');key('right')
        snap('wrist')
        key('down');snap('off-wrist')
        # Use the default directly. Saving a layout would mask a bad default.
        key('right');first=snap('first-region',1)
        assert sideways_menu(first), 'First frame must already be sideways'
        gravity(0,0,-1000)
        assert palette(snap('flat-region',1))==palette(first)
        gravity(300,20,-950)
        right=snap('right-region',-1)
        assert palette(right)==half_turn(palette(first))
        gravity(-300,20,-950)
        left=snap('left-region',1)
        assert palette(left)==palette(first)
        print('Immediate sideways launch, flat watch and shallow tilts passed',flush=True)
        key('left');key('right')
        hold();top=snap('manual-top',1)
        hold();bottom=snap('manual-bottom',1)
        assert palette(top)!=palette(bottom)
        key('right');gravity(-1000,0)
        assert palette(snap('manual-region',-1))==palette(right)
        key('left');key('right');hold();key('right')
        gravity(-1000,0)
        assert palette(snap('auto-region',1))==palette(left)
        print('Manual side held against opposite tilt and returned to Auto',flush=True)
        key('right',2);snap('left-ready',1)
        key('right');time.sleep(.6);snap('left-play',1)
        key('up',2);snap('left-tap',1)
        key('left');key('up');snap('left-settings',1)
        hold('down');top_controls=snap('top-controls',1);key('left')
        hold();locked=snap('locked',1)
        gravity(1000,0)
        opposite=snap('locked-opposite',1)
        hold()
        gravity(1000,0);right=snap('right-settings',-1)
        hold('up');bottom_controls=snap('bottom-controls',-1);key('left')
        assert palette(top_controls)==half_turn(palette(bottom_controls))
        key('left');snap('right-pause',-1)
        key('right');time.sleep(.55);snap('right-play',-1)
        key('down',2);snap('right-tap',-1)
        key('left');gravity(0,-1000)
        pause=snap('vertical-pause',-1)
        assert sideways_menu(pause)
        locked_ok=palette(opposite)==palette(locked)
        assert locked_ok and palette(opposite)!=palette(right)
        key('left');key('right',2);key('down');key('right')
        assert not sideways_menu(snap('wrist-region'))
        print('Lock, unlock, vertical stability and return to Wrist Mode passed',flush=True)
if __name__=='__main__':run()
