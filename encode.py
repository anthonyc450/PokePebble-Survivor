"""Convert supplied SpriteCollab idle frames to Pebble ARGB8."""
from PIL import Image
from pathlib import Path
with open("src/c/art.h","w") as out:
    print("// SpriteCollab, CC BY-NC 4.0. See README for authors.",file=out)
    for idx,dex in enumerate([4,1,7,19,94,41,25]):
        sheet=Image.open(Path("build/art")/f"{dex}.png").convert("RGBA")
        w=40 if dex==25 else 32
        for frame in range(2):
            x=w*frame
            im=sheet.crop((x,0,x+w,sheet.height//8))
            im=im.crop(im.getbbox())
            data=[*im.size]
            for r,g,b,a in im.getdata():
                data.append(192 | (r>>6)<<4 | (g>>6)<<2 | (b>>6) if a else 0)
            print(f"static const unsigned char art{idx}_{frame}[]={{"+",".join(map(str,data))+"};",file=out)
    print("static const unsigned char *const frames[][2]={",file=out)
    for i in range(7):
        print(f"{{art{i}_0,art{i}_1}},",file=out)
    print("};",file=out)
