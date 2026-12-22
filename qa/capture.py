"""Record the isolated special-move fixture from the Emery emulator monitor."""
import re,socket,struct,subprocess,sys,tempfile,time,zlib
from pathlib import Path

root=Path(__file__).resolve().parents[1]
pebble=Path.home()/'.local/bin/pebble'
dest=root/'build'/('ranged-frames' if '--ranged' in sys.argv else 'special-frames')
dest.mkdir(exist_ok=True)

def monitor_port():
    active=subprocess.check_output(['pgrep','-af',r'^[^ ]*qemu[^ ]* .*'],text=True)
    for line in active.splitlines():
        if 'emery' not in line.lower():continue
        match=re.search(r'-monitor\s+tcp:[^:]*:(\d+)',line)
        if match:return int(match.group(1))
    raise RuntimeError('Emery emulator not running')

def command(s,cmd=None):
    if cmd:s.sendall((cmd+'\n').encode())
    buf=b''
    while not buf.endswith(b'(qemu) '):
        part=s.recv(8192)
        if not part:raise EOFError
        buf+=part
    return buf

def screen(s,path):
    command(s,'screendump '+str(path))
    data=path.read_bytes()
    assert re.match(rb'P6\s+200\s+228\s+255\s',data)
    return data[-200*228*3:]

def png(path,pixels,width=200,height=228):
    def chunk(tag,data):
        return struct.pack('>I',len(data))+tag+data+struct.pack('>I',zlib.crc32(tag+data))
    assert len(pixels)==width*height*3
    header=struct.pack('>IIBBBBB',width,height,8,2,0,0,0)
    step=width*3
    body=b''.join(b'\0'+pixels[n:n+step] for n in range(0,len(pixels),step))
    path.write_bytes(b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',header)+chunk(b'IDAT',zlib.compress(body))+chunk(b'IEND',b''))

def record():
    subprocess.run([str(pebble),'install','--emulator','emery'],cwd=root/'build/preview',check=True,timeout=50)
    time.sleep(1.7)
    frames=[]
    with socket.create_connection(('127.0.0.1',monitor_port()),timeout=5) as s,tempfile.TemporaryDirectory() as tmp:
        command(s)
        path=Path(tmp)/'frame.ppm'
        command(s,'sendkey right 80')
        start=time.monotonic()
        for i in range(270):
            time.sleep(max(0,start+.1*i-time.monotonic()))
            frames.append(screen(s,path))
    for i,pixels in enumerate(frames):png(dest/f'{i:03}.png',pixels)
    print('Recorded',len(frames),'frames,',len(set(frames)),'distinct')

if __name__=='__main__':record()
