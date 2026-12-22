"""Encode the supplied PokéTide action sheets for the Time 2 build."""
from pathlib import Path
from PIL import Image
import zipfile,sys,io
archive=zipfile.ZipFile(sys.argv[1])
def load(path):
    return Image.open(io.BytesIO(archive.read("poketide-main/assets/"+path))).convert("RGBA")
out=Path("src/c/motion.h").open("w")
def emit(name,im,trim=True):
    if trim and im.getbbox():
        im=im.crop(im.getbbox())
    data=[*im.size]
    for r,g,b,a in im.get_flattened_data():
        data.append(192|(r>>6)<<4|(g>>6)<<2|(b>>6) if a>65 else 0)
    print(f"static const unsigned char {name}[]={{"+",".join(map(str,data))+"};",file=out)
    return name
def table(name,rows):
    print(f"static const unsigned char *const {name}[][{len(rows[0])}]={{",file=out)
    for row in rows:print("{"+",".join(row)+"},",file=out)
    print("};",file=out)
walk=[];attacks=[];hurt=[]
for i,dex in enumerate([4,1,7,19,94,41,25]):
    def action(kind,w,poses):
        sheet=load(f"pokemon/{dex}/{kind}.png")
        h=sheet.height//8
        return [emit(f"{kind}{i}_{j}",sheet.crop((x*w,y*h,x*w+w,y*h+h))) for j,(x,y) in enumerate(poses)]
    walk.append(action("Walk",[32,40,32,48,32,32,32][i],[(x,y) for y in (0,2,4,6) for x in (0,1)]))
    if i in (0,1,2,6):
        attacks.append(action("Shoot",40 if dex in (7,25) else 32,[(2,0),(5,0)]))
        hurt.append(action("Hurt",40 if dex in (1,7) else 48,[(0,0),(1,0)]))
table("walk_frames",walk)
table("attack_frames",attacks)
table("hurt_frames",hurt)
sheet=load("vfx/levelup.png")
fx=bytearray()
for i,n in enumerate(range(3,96,8)):
    x,y=n%25*158,n//25*138
    im=sheet.crop((x,y,x+158,y+138)).resize((46,40),Image.Resampling.BOX)
    fx+=bytes(im.size)
    fx+=bytes((192|(r>>6)<<4|(g>>6)<<2|(b>>6)) if a>65 else 0 for r,g,b,a in im.get_flattened_data())
Path("resources/levels.bin").write_bytes(fx)
out.close()

# Directional poses use the same down/left/up/right row order as walking.
out=Path("src/c/effects_art.h").open("w")
poses=[]
for i,dex in enumerate([4,1,7,25]):
    row=[]
    for kind,w,n in (("Shoot",[32,32,40,40][i],4),("Attack",[64,64,64,80][i],5)):
        sheet=load(f"pokemon/{dex}/{kind}.png")
        h=sheet.height//8
        for y in (0,2,4,6):
            row.append(emit(f"cast_{i}_{kind}_{y}",sheet.crop((n*w,y*h,n*w+w,y*h+h))))
    poses.append(row)
table("cast_pose",poses)
hits=[]
for name,w,h,indices in [
    ("s3-hit-fire",79,63,[0,1,2,3]),
    ("s3-hit-grass",79,63,[0,1,2,3]),
    ("s3-hit-water",79,63,[0,1,2,3]),
    ("zap",119,69,[0,2,4,6]),
    ("s3-poof",84,71,[0,1,3,4])]:
    sheet=load("vfx/"+name+".png")
    row=[]
    for n in indices:
        frame=sheet.crop((n*w,0,n*w+w,h)).resize((22,17),Image.Resampling.BOX)
        row.append(emit(f"impact_{len(hits)}_{n}",frame,False))
    hits.append(row)
table("impact_art",hits)
sheet=load("moves12/fx-rollout-boulder.png")
w=sheet.width//4
table("rocks",[[emit(f"stone_{i}",sheet.crop((i*w,0,i*w+w,sheet.height))) for i in range(4)]])
out.close()
