"""Verify the watch decoder against a clean import of the supplied artwork."""
import os, re, runpy, shutil, subprocess, sys, tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[1]
archive = Path(sys.argv[1]).resolve()
# IDs are from qa/pebble.h, independent of platform SDK ordering.
banks = {'actors.bin':4, 'encounters.bin':0, 'evolutions.bin':5, 'evo-fx.bin':6,
         'small-actors.bin':7, 'small-evolutions.bin':8, 'levelpack.bin':1}

with tempfile.TemporaryDirectory() as folder:
    work = Path(folder)
    (work/'src/c').mkdir(parents=True)
    (work/'resources').mkdir()
    for name in ('starters.dat','levels.bin'):
        shutil.copyfile(root/'resources'/name, work/'resources'/name)
    os.chdir(work)
    sys.argv[1] = str(archive)
    source = runpy.run_path(str(root/'world_art.py'))
    os.chdir(root)
    for name in ['src/c/sprite_codes.h']+['resources/'+n for n in banks]:
        assert (work/name).read_bytes() == (root/name).read_bytes(), name
    read = source['read']
    dex = read('js/data/pokedex.js').decode()
    en = read('js/data/lang-en.js').decode()
    table = dict(re.findall(r'"(text\.[a-z0-9]+)":\s*"([^"]+)"',en))
    keys = {int(n):key for n,key in re.findall(r'"dex":(\d+),"name":G.L\(\'([^\']+)\'',dex)}
    labels = re.findall(r'"([A-Za-z]+)"',(root/'src/c/evolution_view.h').read_text().split('};')[0])
    assert labels == [table[keys[n]] for n in source['forms']]
    print('All 49 evolved names match the source IDs.',flush=True)
    with (work/'reference.dat').open('w+b') as data:
        for name,frames in source['banks'].items():
            data.write(bytes([banks[name]])+len(frames).to_bytes(2,'little'))
            for header,pixels in frames:
                data.write(header[:2])
                data.write(bytes(header[2+i] if i else 0 for i in pixels))
        data.seek(0)
        subprocess.run(['gcc','-Iqa','-O2','qa/source_pixels.c','-o',work/'pixels'],check=True)
        subprocess.run([work/'pixels'],stdin=data,check=True)
