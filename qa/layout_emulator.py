"""Open the real settings, preview the four movement choices and save one."""
from rotate_emulator import sdk
from capture import root,screen,command,monitor_port,png
import socket,time,tempfile
from pathlib import Path

out=root/'build'/'controls'
out.mkdir(exist_ok=True)
def run():
    sdk('install');time.sleep(1.7)
    with socket.create_connection(('127.0.0.1',monitor_port()),timeout=5) as s,tempfile.TemporaryDirectory() as d:
        command(s)
        def key(name,n=1):
            for _ in range(n):
                command(s,'sendkey '+name+' 80')
                time.sleep(.4)
        def hold(name):
            sdk('emu-button','click',name,'--duration','650')
            time.sleep(.25)
        def snap(label):
            p=screen(s,Path(d)/'screen.ppm')
            png(out/(label+'.png'),p)
            return p
        key('up',2);key('right')
        start=snap('settings')
        hold('up')
        profiles=[]
        for i in range(4):
            profiles.append(snap(f'layout-{i}'))
            if i<3:key('down')
        assert len(set(profiles))==4
        key('left');snap('cancel')
        hold('down');key('down');key('right')
        changed=snap('saved')
        key('left');key('right')
        again=snap('reopen')
        hold('up');key('up');key('right')
        restored=snap('restored')
        assert start==restored and start!=changed and changed==again
        key('left')
        print('Four movement pages, cancel, apply, reopen and restore passed')
if __name__=='__main__':run()
