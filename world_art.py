"""Encode additional partner, regional and encounter sprites from the supplied archive."""
import sys,io,re,zipfile
from pathlib import Path
from PIL import Image
z=zipfile.ZipFile(sys.argv[1])
def read(name):return z.read("poketide-main/"+name)
meta=read("js/data/sprites-meta.js").decode()+read("js/data/sprites-forms.js").decode()
# Regions, biomes, rift types, Judgment, cave progression and Mega partners.
ids=[150,249,382,483,643,716,791,888,1007,251,377,383,
 486,146,245,492,145,144,639,793,645,641,151,649,719,487,384,491,379,785,493,
 92,261,93,359,429,571,262,356,430,609,477,442,709,711,229,426,197,461,354,
 '6/f/0001','65/f/0001','382/f/0001','310/f/0001',
 19,161,263,399,504,659,734,819,915,10,74,218,
 16,163,276,396,519,661,731,821,928,43,41,322]
data=bytearray()
for idx,key in enumerate(ids):
    mt=re.search(r"^  '?"+str(key)+r"'?: .*?\"Idle\":\{\"w\":(\d+),\"h\":(\d+),\"n\":(\d+)",meta,re.M)
    assert mt,key
    w,h,n=map(int,mt.groups())
    sheet=Image.open(io.BytesIO(read(f"assets/pokemon/{key}/Idle.png"))).convert("RGBA")
    for frame in (0,min(n-1,1)):
        im=sheet.crop((frame*w,0,(frame+1)*w,h))
        im=im.crop(im.getbbox())
        limit=16 if idx>=54 or 31<=idx<37 else 24
        im.thumbnail((limit,limit),Image.Resampling.NEAREST)
        pixels=bytes((192|(r>>6)<<4|(g>>6)<<2|(b>>6)) if a>100 else 0 for r,g,b,a in im.get_flattened_data())
        data+=bytes(im.size)+pixels.ljust(576,b'\0')
Path("resources/encounters.bin").write_bytes(data)
Path("resources/encounters-credits.md").write_bytes(read("CREDITS.md"))
print(len(ids),len(data))
