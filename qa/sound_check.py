"""Audition the event notes sent to the SDK, without emulating speaker hardware."""
import math,subprocess,wave
from pathlib import Path
from array import array
subprocess.run(['gcc','-O2','-DPBL_PLATFORM_EMERY','feedback_test.c','-o','build/feedback_trace'],check=True)
events=subprocess.check_output(['build/feedback_trace','trace'],text=True).splitlines()
assert len(events)==12
rate=24000
pcm=array('h')
for line in events:
    volume,*notes=line.split()
    amp=int(volume)*275
    for note in notes:
        midi,waveform,ms=map(int,note.split(','))
        hz=440*2**((midi-69)/12)
        n=ms*rate//1000
        for t in range(n):
            phase=t*hz/rate%1
            v=(1 if phase<.5 else -1) if not waveform else 1-4*abs(phase-.5)
            pcm.append(int(v*amp*min(1,t/24,(n-t)/48)))
    pcm.extend([0]*int(rate*.18))
assert 0<max(pcm)<32767 and min(pcm)>-32768
with wave.open('build/sound-check.wav','wb') as w:
    w.setparams((1,2,rate,len(pcm),'NONE','not compressed'))
    w.writeframes(pcm.tobytes())
print(len(events),'cues,',len(pcm)/rate,'seconds. Peak sample',max(pcm))
