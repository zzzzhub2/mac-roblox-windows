import sys
from PIL import Image

im = Image.open(sys.argv[1])
im.size = max(im.info["sizes"], key=lambda s: s[0] * s[2])
im.load()
im = im.convert("RGBA")
solid = im.getchannel("A").point(lambda a: 255 if a > 200 else 0).getbbox()
print("icon", im.size, "content", solid)
im = im.crop(solid).resize((256, 256), Image.LANCZOS)
im.save(sys.argv[2], sizes=[(s, s) for s in (16, 20, 24, 32, 40, 48, 64, 128, 256)])
