#!/usr/bin/env python3
"""make_release.py - Stronkie's Opoly floppies (full + demo), hard drive zip.
  make_release.py <version>
Needs: tools/build.sh run, src/install.s assembled to build/Install.
Writes build/StronkieOpoly_V<v>_nointro.adf, ..._Demo_nointro.adf and the hard drive zip;
the boot intro is added afterwards with the toolkit's add_intro.py."""
import os, sys, shutil, subprocess, zipfile
from PIL import Image, ImageDraw
TK = os.environ['AMIGA_TK']
sys.path.insert(0, os.path.join(TK, 'tools'))
from make_disk import diskobject, drawer_image, install_image

VER = sys.argv[1]
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = os.path.join(ROOT, 'build')
NAME = 'StronkieOpoly'
EXE = 'SOpoly'
VOL = "Stronkie's Opoly"

def game_icon():
    """52x26, Workbench colours 0 blue 1 white 2 black 3 orange: a little board with a house"""
    im = Image.new('P', (52, 26), 0)
    d = ImageDraw.Draw(im)
    d.rectangle([8, 0, 43, 25], fill=1, outline=2)
    for i in range(5):
        d.rectangle([8 + i * 7, 0, 8 + i * 7 + 7, 5], outline=2, fill=3 if i % 2 == 0 else 1)
        d.rectangle([8 + i * 7, 20, 8 + i * 7 + 7, 25], outline=2, fill=3 if i % 2 else 1)
    d.rectangle([17, 8, 34, 17], fill=0, outline=2)
    d.polygon([(22, 14), (25, 10), (28, 14)], fill=3, outline=2)
    d.rectangle([23, 14, 27, 17], fill=3, outline=2)
    return im

def disk(folder, exe_packed, demo):
    if os.path.exists(folder):
        shutil.rmtree(folder)
    os.makedirs(os.path.join(folder, 's'))
    shutil.copy(exe_packed, os.path.join(folder, EXE))
    open(os.path.join(folder, EXE + '.info'), 'wb').write(diskobject(3, game_icon()))
    rd = open(os.path.join(ROOT, 'ReadMe.txt'), 'rb').read().replace(b'\r\n', b'\n')
    open(os.path.join(folder, 'ReadMe.txt'), 'wb').write(rd)
    if not demo:
        shutil.copy(os.path.join(B, 'Install'), os.path.join(folder, 'Install'))
        open(os.path.join(folder, 'Install.info'), 'wb').write(diskobject(3, install_image()))
    open(os.path.join(folder, 's', 'startup-sequence'), 'wb').write((EXE + '\n').encode())

os.makedirs(os.path.join(B, 'pk'), exist_ok=True)
for demo in (0, 1):
    src = os.path.join(B, EXE + ('Demo' if demo else ''))
    packed = os.path.join(B, 'pk', EXE + ('Demo' if demo else ''))
    subprocess.check_call([sys.executable, os.path.join(TK, 'tools', 'pack', 'crunch.py'), src, packed])
    folder = os.path.join(B, 'disk_demo' if demo else 'disk')
    disk(folder, packed, demo)
    out = os.path.join(B, '%s_%s_nointro.adf' % (NAME, 'Demo' if demo else 'V' + VER))
    subprocess.check_call([sys.executable, os.path.join(TK, 'tools', 'adf.py'), 'build', out, VOL + (' Demo' if demo else ''), folder, os.path.join(TK, 'tools', 'bootblock.bin')])

# hard drive / CF card zip (plain program)
zname = os.path.join(B, '%s_V%s_harddrive.zip' % (NAME, VER))
with zipfile.ZipFile(zname, 'w', zipfile.ZIP_DEFLATED) as z:
    z.writestr(NAME + '/' + EXE, open(os.path.join(B, EXE), 'rb').read())
    z.writestr(NAME + '/' + EXE + '.info', diskobject(3, game_icon()))
    z.writestr(NAME + '/ReadMe.txt', open(os.path.join(ROOT, 'ReadMe.txt'), 'rb').read())
    z.writestr(NAME + '.info', diskobject(2, drawer_image()))
game_icon().convert('RGB').save(os.path.join(B, 'icon_preview.png'))
print('release files in build/')

# WHDLoad drawer (zip): own slave, no Kickstart image needed
import importlib.util
spec = importlib.util.spec_from_file_location('mw', os.path.join(TK, 'tools', 'make_whdload.py'))
src_mw = open(os.path.join(TK, 'tools', 'make_whdload.py')).read()
src_mw = src_mw[:src_mw.index('# ---------------------------------------------------------------- LhA')]
mw = {'__file__': os.path.join(TK, 'tools', 'make_whdload.py'), '__name__': 'mw'}
exec(compile(src_mw.replace("VER = sys.argv[1] if len(sys.argv) > 1 else '2.7'", "VER = '0'"), 'mw', 'exec'), mw)
proj = mw['diskobject'](4, game_icon(), tool='WHDLoad', tooltypes=('PRELOAD',))
wname = os.path.join(B, '%s_V%s_WHDLoad.zip' % (NAME, VER))
with zipfile.ZipFile(wname, 'w', zipfile.ZIP_DEFLATED) as z:
    z.writestr(NAME + '/' + NAME + '.slave', open(os.path.join(B, NAME + '.slave'), 'rb').read())
    z.writestr(NAME + '/' + NAME + '.info', proj)
    z.writestr(NAME + '/data/' + EXE, open(os.path.join(B, EXE), 'rb').read())
    z.writestr(NAME + '/ReadMe.txt', open(os.path.join(ROOT, 'ReadMe.txt'), 'rb').read())
    z.writestr(NAME + '.info', diskobject(2, drawer_image()))
print('WHDLoad:', os.path.basename(wname))
