"""Save the Time 2 emulator capture as a looping, pixel-doubled GIF.
Reads the unfiltered RGB screen captures produced by capture.py.
"""
from pathlib import Path
import struct,sys,zlib
from itertools import groupby
from capture import root,dest

def pixels(path):
    buf=path.read_bytes()
    offset=buf.index(b'IDAT')
    size=int.from_bytes(buf[offset-4:offset],'big')
    raw=zlib.decompress(buf[offset+4:offset+4+size])
    assert len(raw)==228*601 and not any(raw[::601])
    return b''.join(raw[j+1:j+601] for j in range(0,len(raw),601))

def encode_raster(data):
    table={bytes([i]):i for i in range(64)}
    bits=7
    accum=nb=0
    compressed=bytearray()
    def emit(value):
        nonlocal accum,nb
        accum|=value<<nb
        nb+=bits
        while nb>=8:
            compressed.append(accum&255)
            accum>>=8
            nb-=8
    emit(64)
    code=66
    prefix=b''
    symbols=[bytes([i]) for i in range(64)]
    for i in data:
        child=prefix+symbols[i]
        if child in table:
            prefix=child
            continue
        emit(table[prefix])
        if code==1<<bits and bits<12:bits+=1
        if code<4096:
            table[child]=code
            code+=1
        prefix=symbols[i]
    emit(table[prefix])
    if code==1<<bits and bits<12:bits+=1
    emit(65)
    if nb:compressed.append(accum)
    yield b'\x06'
    for i in range(0,len(compressed),255):
        block=compressed[i:i+255]
        yield bytes([len(block)])+block
    yield b'\0'

def upscale(frame):
    data=bytearray()
    for r in range(0,len(frame),600):
        row=frame[r:r+600]
        indexes=bytes((a>>6)<<4|(b>>6)<<2|(c>>6) for a,b,c in zip(row[0::3],row[1::3],row[2::3]))
        doubled=bytearray(400)
        doubled[::2]=indexes
        doubled[1::2]=indexes
        data.extend(doubled*2)
    return data

if __name__=='__main__':
    frames=[pixels(p) for p in sorted(dest.glob('???.png'))]
    # Verify one complete cycle of the 12 nameplates before saving it.
    runs=[]
    for label,group in groupby(frames,key=lambda d:d[:600*21]):
        items=list(group)
        if len(items)>=8:runs.append((label,items))
    ranged='--ranged' in sys.argv
    count=5 if ranged else 12
    assert len(runs)>=count and len(set(tag for tag,_ in runs[:count]))==count
    clip=[f for tag,items in runs[:count] for f in items]
    print('Frames per attack:',[len(items) for _,items in runs[:count]])
    w,h=400,456
    name='ranged' if ranged else 'specials'
    with (root.parent/f'PokePebble-3.5-{name}.gif').open('wb') as gif:
        gif.write(b'GIF89a'+struct.pack('<HHBBB',w,h,0xf5,0,0))
        gif.write(bytes(v*85 for i in range(64) for v in (i>>4,(i>>2)&3,i&3)))
        gif.write(b'!\xff\x0bNETSCAPE2.0\x03\x01\0\0\0')
        for frame,group in groupby(clip):
            duration=10*len(list(group))
            gif.write(b'!\xf9\x04\x04'+struct.pack('<H',duration)+b'\0\0')
            gif.write(b','+struct.pack('<HHHHB',0,0,w,h,0))
            for chunk in encode_raster(upscale(frame)):gif.write(chunk)
        gif.write(b';')
    print('Recorded',len(clip)/10,'seconds')
