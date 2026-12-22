"""Record a real, unmodified run in the release Emery emulator."""
from capture import command, screen, png, root, monitor_port
from recording import encode_raster
from rotate_emulator import sdk, sideways_menu
from pathlib import Path
from itertools import groupby
import socket, struct, tempfile, time

out = root / 'media'
raw = root / 'build' / 'store-clip'
out.mkdir(exist_ok=True)
raw.mkdir(exist_ok=True)

def capture():
    sdk('install')
    time.sleep(1.7)
    frames=[]
    with socket.create_connection(('127.0.0.1', monitor_port()),timeout=6) as s, tempfile.TemporaryDirectory() as tmp:
        command(s)
        path=Path(tmp)/'screen.ppm'
        def tap(key,count=1):
            for _ in range(count):
                command(s,'sendkey '+key+' 85')
                time.sleep(.35)
        tap('down',3)       # Pikachu
        png(raw/'partner.png',screen(s,path))
        tap('right')
        tap('down',4)       # Mega
        tap('right')
        assert not sideways_menu(screen(s,path)), 'Start with a fresh emulator'
        png(raw/'wrist.png',screen(s,path))
        tap('down')
        png(raw/'off-wrist.png',screen(s,path))
        tap('up')
        tap('right',4)      # Wrist, Kanto, rift type, difficulty
        png(raw/'ready.png',screen(s,path))
        tap('right')
        keys={3:'up 80',7:'up 80',11:'down 820',23:'down 80',28:'down 80',
              32:'up 900',45:'down 80',48:'down 80',54:'down 730',66:'up 80',
              70:'up 80',74:'up 80',78:'up 850',91:'down 80',95:'down 80',
              99:'down 740',111:'up 80',115:'up 80',120:'up 700',133:'down 80'}
        start=time.monotonic()
        for n in range(145):
            time.sleep(max(0,start+.1*n-time.monotonic()))
            if n in keys:command(s,'sendkey '+keys[n])
            frames.append(screen(s,path))
        tap('left')
    for i,frame in enumerate(frames):png(raw/f'{i:03}.png',frame)
    print(len(set(frames)),'distinct frames',flush=True)
    return frames

def save(frames):
    with (out/'emery_gameplay.gif').open('wb') as gif:
        gif.write(b'GIF89a'+struct.pack('<HHBBB',200,228,0xf5,0,0))
        gif.write(bytes(v*85 for i in range(64) for v in (i>>4,(i>>2)&3,i&3)))
        gif.write(b'!\xff\x0bNETSCAPE2.0\x03\x01\0\0\0')
        for frame,group in groupby(frames):
            duration=10*len(list(group))
            gif.write(b'!\xf9\x04\x04'+struct.pack('<H',duration)+b'\0\0')
            gif.write(b','+struct.pack('<HHHHB',0,0,200,228,0))
            indexes=bytes((a>>6)<<4|(b>>6)<<2|(c>>6) for a,b,c in zip(frame[0::3],frame[1::3],frame[2::3]))
            for chunk in encode_raster(indexes):gif.write(chunk)
        gif.write(b';')

if __name__=='__main__':save(capture())
