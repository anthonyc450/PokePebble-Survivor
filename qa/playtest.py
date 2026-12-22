"""Play the installed release through the emulator buttons and screen only."""
import subprocess,sys,time
from emulator_modes import run,pebble,png,root

out=root/'build'/'playtest-36'
out.mkdir(exist_ok=True)
def state(p):
    # The combat XP bar spans the field. It also works on a dark cave floor.
    line=p[205*600:206*600]
    if line.count(b'\x55\x55\x55')+line.count(b'\0\xff\xaa')>155:return 'arena'
    gold=b'\xff\xaa\0'
    # The colored special row is wider than a boon card. Their vertical
    # positions overlap, so check the outer pixels before the card rows.
    for y in (40,69,98,126):
        if p[600*y+567:600*y+576]==gold*3:return 'special'
    for y in (89,122,156):
        if p[600*y+60:600*y+540].count(gold)>100:return 'upgrade'
    return 'other'

def play(mode,key,snap):
    def save(label,p):
        png(out/f'{mode:02}-{label}.png',p)
    start=time.monotonic()
    end=start+55
    key('right')
    frames=set()
    picks=visits=attempts=steps=0
    warning=False
    next_hold=end
    next_tap=start+1
    while time.monotonic()<end:
        p=snap()
        frames.add(hash(p))
        screen=state(p)
        if not warning and screen=='arena' and p[600*23:600*24].count(b'\xff\x55\x55')>8:
            if mode!=8 or time.monotonic()-start>2.4:
                save('boss',p)
                warning=True
        if screen=='other':
            time.sleep(.35)
            p=snap()
            if state(p)!='other':continue
            save('end',p)
            break
        if screen=='upgrade':
            # Choose the actual starter and second boons before using the menu.
            if picks<2:
                # A movement tap may have finished as the card appeared.
                # Check which card is highlighted before pressing Select.
                for _ in range(3):
                    p=snap()
                    if p[156*600+60:156*600+540].count(b'\xff\xaa\0')>100:break
                    key('up')
                else:raise RuntimeError('Cannot select a boon')
            if picks<3:save(f'offer-{picks+1}',snap())
            key('right')
            if picks<3:save(f'details-{picks+1}',snap())
            if picks==0:
                key('up')
                save('compare',snap())
                key('down')
                key('left')
                assert state(snap())=='upgrade'
                key('right')
            key('right')
            picks+=1
            if picks==2:next_hold=time.monotonic()+.15
        elif screen=='special':
            visits+=1
            if visits==1:
                save('learned',p)
                key('down')
                save('next',snap())
            key('right')
            save(f'cast-{visits}',snap())
            next_hold=time.monotonic()+15
        elif time.monotonic()>=next_hold:
            subprocess.run([str(pebble),'emu-button','--emulator','emery','click',
                            'select','--duration','750'],check=True,timeout=15)
            next_hold=time.monotonic()+5
            attempts+=1
            time.sleep(.2)
        elif time.monotonic()>=next_tap:
            key('up' if (steps//6)%2==0 else 'down')
            steps+=1
            next_tap=time.monotonic()+.52
        else:time.sleep(.19)
    save('last',snap())
    msg=(f'mode={mode} seconds={time.monotonic()-start:.1f} distinct={len(frames)} '
         f'taps={steps} upgrades={picks} holds={attempts} menus={visits}')
    print(msg,flush=True)
    (out/f'{mode:02}.txt').write_text(msg+'\n')
    assert len(frames)>4, 'No active gameplay detected'

if __name__=='__main__':
    for mode in (map(int,sys.argv[1:]) if len(sys.argv)>1 else range(13)):
        run(mode,play)
