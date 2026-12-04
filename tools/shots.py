import sys, glob, os
from PIL import Image
d = sys.argv[1]; names = sys.argv[2:]
for f in glob.glob(d + '/*.ppm'):
    Image.open(f).resize((640, 512), Image.NEAREST).save(f[:-4] + '.png')
if names:
    ims = [Image.open(d + '/' + n + '.png') for n in names]
    W = Image.new('RGB', (1280, 512 * ((len(ims) + 1) // 2)))
    for i, im in enumerate(ims): W.paste(im, ((i % 2) * 640, (i // 2) * 512))
    W.save('/tmp/m.png')
