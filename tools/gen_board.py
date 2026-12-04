#!/usr/bin/env python3
"""gen_board.py - Stronkie's Opoly V0.2 graphics: the painted 32-colour board.
Writes src/boardgfx.c / .h:
  game_pal[32]      the game screen palette (16-31 are also the sprite colours)
  board_img         256x256, 5 planes of 32 bytes per line: wood table, shaded
                    squares, colour bands, pixel-art icons, labels, corners and
                    the centre panel background
  logo_img          the Stronkie's Opoly sign from Mark's banner (centre)
  mascot_img        Fluffy Stronkie with the top hat (portrait)
and build/board_preview.png
Usage: gen_board.py <banner.png> <outdir>"""
import os, sys
import numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fonts import F8, F3

BANNER, OUT = sys.argv[1], sys.argv[2]
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

PAL = [0x000, 0xFFF, 0xDEC, 0x999, 0x841, 0x6CF, 0xE5A, 0xF80,
       0xD11, 0xFD0, 0x1A3, 0x13A, 0x334, 0xFB0, 0x742, 0x48F,
       0x421, 0x310, 0xFFE, 0xFE3, 0x9B8, 0x600, 0xFCC, 0xF33,
       0xA75, 0x014, 0xADF, 0x59F, 0x112, 0x030, 0xBFB, 0x3D4]
K, W, MINT, GREY, BROWN, LBLUE, PINK, ORANGE, RED, YELLOW, GREEN, DBLUE, SLATE, GOLD, WOOD, PBLUE = range(16)
DWOOD, DKBR, CREAM, PYEL, MSHADE, DKRED, LPINK, PRED, LWOOD, DKBLUE, LBLU2, PBLU2, DSLATE, DKGRN, LGRN, PGRN = range(16, 32)
GROUP = [BROWN, LBLUE, PINK, ORANGE, RED, YELLOW, GREEN, DBLUE]
GROUP_DARK = [DKBR, PBLUE, DKRED, BROWN, DKRED, ORANGE, DKGRN, DKBLUE]
GROUP_LIGHT = [LWOOD, LBLU2, LPINK, PYEL, LPINK, CREAM, LGRN, PBLU2]
rgb = np.array([[((p >> 8) & 15) * 17, ((p >> 4) & 15) * 17, (p & 15) * 17] for p in PAL], np.uint8)

S = 256
img = np.zeros((S, S), np.uint8)
BAYER = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]) / 16.0

def px(x, y, c):
    if 0 <= x < S and 0 <= y < S: img[y, x] = c
def rect(x, y, w, h, c):
    img[max(0, y):max(0, y + h), max(0, x):max(0, x + w)] = c
def frame(x, y, w, h, c):
    rect(x, y, w, 1, c); rect(x, y + h - 1, w, 1, c); rect(x, y, 1, h, c); rect(x + w - 1, y, 1, h, c)
def dith(x, y, w, h, c1, c2, t):
    """mix c2 into c1 with amount t (0..1), ordered dither"""
    for yy in range(y, y + h):
        for xx in range(x, x + w):
            px(xx, yy, c2 if BAYER[yy & 3, xx & 3] < t else c1)
def text3(x, y, s, c):
    for ch in s.upper():
        g = F3.get(ch, F3[' '])
        for r, row in enumerate(g):
            for cc, b in enumerate(row):
                if b == '#': px(x + cc, y + r, c)
        x += 4
def text3c(cx, y, s, c): text3(cx - (len(s) * 4 - 1) // 2, y, s, c)
def text8(x, y, s, c, sh=None):
    for ch in s.upper():
        g = F8.get(ch, F8['?'])
        for r, row in enumerate(g):
            for cc, b in enumerate(row):
                if b == '#':
                    if sh is not None: px(x + cc + 1, y + r + 1, sh)
        for r, row in enumerate(g):
            for cc, b in enumerate(row):
                if b == '#': px(x + cc, y + r, c)
        x += 8

CMAP = {'k': K, 'w': W, 'r': RED, 'y': YELLOW, 'g': GREEN, 'b': DBLUE, 'l': LBLUE, 'o': ORANGE, 'p': PINK,
        'n': BROWN, 'e': GREY, 'd': DSLATE, 's': GOLD, 'c': CREAM, 'm': MSHADE, 'u': PBLUE, 'W': WOOD, 'R': DKRED, 'G': DKGRN}
ICONS = {
 'ball': ["..kkkkkk..", ".kwwwwwwk.", "kwrwwwwrwk", "kwwrwwrwwk", "kwwrwwrwwk", "kwwrwwrwwk", "kwwrwwrwwk", "kwrwwwwrwk", ".kwwwwwwk.", "..kkkkkk.."],
 'car': ["..........", "...kkkk...", "..kllllk..", ".kkkkkkkk.", "krrrrrrrrk", "kryrrrryrk", "kkkkkkkkkk", ".kek..kek.", ".kkk..kkk.", ".........."],
 'trophy': [".kkkkkkkk.", "kskssssksk", "ks.ssss.sk", ".ks.ss.sk.", "..kssssk..", "...kssk...", "....ks....", "...kssk...", "..kkkkkk..", "..kddddk.."],
 'tile': [".kkkkkkk..", ".kccccck..", ".kccrrck..", ".kcrccrk..", ".kccccrk..", ".kcccrck..", ".kccrcck..", ".kcrrrrk..", ".kccccck..", ".kkkkkkk.."],
 'mug': ["..wwwww...", ".kwwwwwk..", ".kyyyyykk.", ".kyyyyyk.k", ".kyyyyyk.k", ".kyyyyykk.", ".kyyyyyk..", ".kyyyyyk..", ".kkkkkkk..", ".........."],
 'ghost': ["...kkkk...", "..kwwwwk..", ".kwwwwwwk.", ".kwkwwkwk.", ".kwkwwkwk.", ".kwwwwwwk.", ".kwwkkwwk.", ".kwwwwwwk.", ".kwkwwkwk.", ".kk.kk.kk."],
 'bolt': ["....kkkk..", "...kyyyk..", "..kyyyk...", ".kyyyykkk.", ".kkkyyyyk.", "...kyyyk..", "..kyyk....", "..kyk.....", ".kyk......", ".kk......."],
 'haunt': ["....k.....", "...kpk....", "..kpppk...", ".kpppppk..", "kkkkkkkkk.", ".kdddddk..", ".kdyddyk..", ".kdddddk..", ".kdkkkdk..", ".kkkkkkk.."],
 'pinball': ["..kkkkkk..", ".keeeeeek.", "kewweeeeek", "kewweeeeek", "keeeeeeeek", "keeeeeeeek", "keeeeeeedk", "keeeeeeddk", ".keeeeddk.", "..kkkkkk.."],
 'rocket': ["....kk....", "...kwwk...", "...kwwk...", "..kwllwk..", "..kwwwwk..", "..kwwwwk..", ".kkwwwwkk.", "krk.kk.krk", "kk..oo..kk", "....oo...."],
 'planet': ["..........", "...kkkk...", "..kuuuuk..", ".kuuuuuuk.", "ssssssssss", ".kuuuuuuk.", "..kuuuuk..", "...kkkk...", "..........", ".........."],
 'snake': ["......kkk.", ".....kgggk", ".....kgkgk", "......kggk", "..kkkkggk.", ".kggggggk.", "kggkkkkk..", "kggk......", ".kggggggk.", "..kkkkkkk."],
 'pipe': ["kkkk......", "keek......", "keekkkkkkk", "keeeeeeeek", "keeeeeeeek", "kkkkkkkeek", "......keek", "......keek", "......kllk", ".......ll."],
 'robot': ["....kk....", "...kwk....", ".kkkkkkk..", ".keeeeek..", ".kryeyrk..", ".keeeeek..", ".kekkkek..", "kkeeeeekk.", "keeeeeeek.", ".kk...kk.."],
 'ship': ["....k.....", "...kek....", "..keeek...", "kkkkkkkkkk", "keeeeeeeek", ".keeeeeek.", "..kkkkkk..", "uuuuuuuuuu", "uluuuluuul", "uuuuuuuuuu"],
 'ferry': ["...kk.....", "...kr.....", ".kkkkkkk..", ".kwkwkwk..", "kkkkkkkkkk", "krrrrrrrrk", ".kwwwwwwk.", "uuuuuuuuuu", "uuluuuuluu", "uuuuuuuuuu"],
 'slot': ["kkkkkkkkk.", "kyyyyyyyk.", "kkkkkkkkkk", "kwrrrrrwkk", "kwwwwrwwkk", "kwwwrwwwk.", "kwwwrwwwk.", "kkkkkkkkk.", "kyyyyyyyk.", "kkkkkkkkk."],
 'tower': ["....kk....", "...kddk...", "...kddk...", "..kddddk..", "..kdydyk..", "..kddddk..", "..kdydyk..", "..kddddk..", ".kddddddk.", "kkkkkkkkkk"],
 'clock': ["..kkkkkk..", ".kwwwwwwk.", "kwwwkwwwwk", "kwwwkwwwwk", "kwwwkkkwwk", "kwwwwwwwwk", "kwwwwwwwwk", ".kwwwwwwk.", "..kkkkkk..", ".........."],
 'train': ["..........", "kkkkkkk...", "krrrrrk...", "krwwrrkkk.", "krwwrrrrrk", "krrrrrrrrk", "kkkkkkkkkk", ".kek.kek..", "..........", "eeeeeeeeee"],
 'pc': ["kkkkkkkkkk", "kllllllllk", "klwllllllk", "kllllllllk", "kllllllllk", "kkkkkkkkkk", "...keek...", ".kkkkkkkk.", ".keeeeeek.", ".kkkkkkkk."],
 'drop': ["....k.....", "....kk....", "...kuuk...", "...kuuk...", "..kuuuuk..", "..kwuuuk..", "..kuuuuk..", "...kuuk...", "....kk....", ".........."],
 'castle': ["kkk.kk.kkk", "kek.kk.kek", "keekkkkeek", "keeeeeeeek", "kekeeeekek", "keeeeeeeek", "keeekkeeek", "keeekkeeek", "kkkkkkkkkk", ".........."],
 'mascot': ["....s.....", "....k.....", "..kkkkkk..", ".kllllllk.", "klwklwklk.", "kllllllllk", "kllkkkkllk", ".kllllllk.", "..kkkkkk..", ".........."],
 'star': ["....kk....", "...kssk...", "kkkksskkkk", "kssssssssk", ".kssssssk.", "..kssssk..", ".kssksssk.", ".ksk..ksk.", "kk......kk", ".........."],
 'crown': ["..........", "k..k..k..k", "kskksksksk", "kssssssssk", "ksrssussrk", "kssssssssk", "kkkkkkkkkk", "..........", "..........", ".........."],
 'coin': ["..kkkkkk..", ".kssssssk.", "ksskkkkssk", "kskssssssk", "kssskkkssk", "kssssssksk", "ksskkkkssk", ".kssssssk.", "..kkkkkk..", ".........."],
 'chest': ["..........", ".kkkkkkkk.", "kWWWWWWWWk", "kWWWWWWWWk", "kkkkkkkkkk", "kssskksssk", "ksssssssk.", "kssssssssk", "kkkkkkkkkk", ".........."],
}
SQ_ICON = {1: 'ball', 2: 'chest', 3: 'car', 4: 'coin', 5: 'train', 6: 'trophy', 8: 'tile', 9: 'mug', 11: 'ghost', 12: 'bolt', 13: 'haunt',
           14: 'pinball', 15: 'rocket', 16: 'snake', 17: 'chest', 18: 'pipe', 19: 'robot', 21: 'ship', 23: 'slot', 24: 'tower', 25: 'train',
           26: 'planet', 27: 'pc', 28: 'drop', 29: 'clock', 31: 'castle', 32: 'trophy', 33: 'chest', 34: 'mascot', 35: 'ferry', 37: 'star',
           38: 'coin', 39: 'crown'}
def icon(x, y, name, scale=1):
    for r, row in enumerate(ICONS[name]):
        for c, ch in enumerate((row + '.' * 10)[:10]):
            if ch != '.':
                for dy in range(scale):
                    for dx in range(scale):
                        px(x + c * scale + dx, y + r * scale + dy, CMAP[ch])

# square data straight from the source
import re
src = open(os.path.join(ROOT, 'src', 'board.c')).read()
SQ = re.findall(r'\{(SQ_\w+), (G_\w+|\d+), (\d+), (?:R0|\{[^}]*\}), \d+, "([^"]*)", "([^"]*)", "([^"]*)", "([^"]*)"\}', src)
assert len(SQ) == 40, len(SQ)
BY, CORNER, CELL = 4, 34, 20
def sqrect(sq):
    if sq == 0: return 214, BY + 214, CORNER, CORNER
    if sq < 10: return 214 - CELL * sq, BY + 214, CELL, CORNER
    if sq == 10: return 0, BY + 214, CORNER, CORNER
    if sq < 20: return 0, BY + 214 - CELL * (sq - 10), CORNER, CELL
    if sq == 20: return 0, BY, CORNER, CORNER
    if sq < 30: return CORNER + CELL * (sq - 21), BY, CELL, CORNER
    if sq == 30: return 214, BY, CORNER, CORNER
    return 214, BY + CORNER + CELL * (sq - 31), CORNER, CELL

# ---- wood table
yy, xx = np.mgrid[0:S, 0:S]
grain = np.sin(yy * 0.55 + 2.2 * np.sin(xx * 0.035 + yy * 0.01) + np.sin(xx * 0.13) * 0.6)
noise = np.random.RandomState(4).rand(S, S) * 0.5
v = grain + noise + BAYER[yy & 3, xx & 3] * 0.6
img[:, :] = np.where(v > 1.05, LWOOD, np.where(v > -0.25, WOOD, DWOOD))
# board shadow + edge
rect(3, BY + 3, 251, 251, DWOOD)
rect(0, BY, 248, 248, K)

# ---- squares
def base_square(x, y, w, h):
    rect(x, y, w, h, MINT)
    dith(x + 1, y + h // 2, w - 2, h // 2 - 1, MINT, MSHADE, 0.18)
    rect(x + 1, y + 1, w - 2, 1, CREAM); rect(x + 1, y + 1, 1, h - 2, CREAM)
    rect(x + 1, y + h - 2, w - 2, 1, MSHADE); rect(x + w - 2, y + 1, 1, h - 2, MSHADE)
    frame(x, y, w, h, K)

def band(x, y, w, h, g, horiz):
    c, d, l = GROUP[g], GROUP_DARK[g], GROUP_LIGHT[g]
    rect(x, y, w, h, c)
    if horiz:
        dith(x, y, w, 2, c, l, 0.5); rect(x, y + h - 1, w, 1, d)
    else:
        dith(x, y, 2, h, c, l, 0.5); rect(x + w - 1, y, 1, h, d)

for sq, (typ, grp, price, name, game, l1, l2) in enumerate(SQ):
    x, y, w, h = sqrect(sq)
    base_square(x, y, w, h)
    side = 0 if sq < 10 else 1 if sq < 20 else 2 if sq < 30 else 3
    cx = x + w // 2
    pr = price if typ in ('SQ_PROP', 'SQ_STATION', 'SQ_UTIL', 'SQ_TAX') else ''
    if typ == 'SQ_GO':
        dith(x + 2, y + 2, w - 4, h - 4, MINT, LGRN, 0.35)
        text3c(cx, y + 3, 'START', K)
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1)):
            text8(x + 9 + dx, y + 10 + dy, 'GO', DKRED)
        text8(x + 9, y + 10, 'GO', RED)
        text3c(cx, y + 20, '+200', DKGRN)
        rect(x + 5, y + 28, 22, 2, RED)
        for i in range(4): rect(x + 4 - i + 1, y + 29 - i, 1, 2 * i + 0, RED); px(x + 5 - i, y + 29 - i, RED); px(x + 5 - i, y + 28 + i, RED)
        continue
    if typ == 'SQ_JAIL':
        rect(x + 11, y + 1, 22, 22, ORANGE); dith(x + 11, y + 12, 22, 11, ORANGE, BROWN, 0.35)
        frame(x + 11, y + 1, 22, 22, K)
        icon(x + 17, y + 5, 'ghost')
        for i in range(5): rect(x + 13 + i * 4, y + 2, 1, 20, DSLATE); rect(x + 14 + i * 4, y + 2, 1, 20, GREY)
        text3(x + 2, y + 2, 'J', K); text3(x + 2, y + 8, 'U', K); text3(x + 2, y + 14, 'S', K); text3(x + 2, y + 20, 'T', K)
        text3(x + 12, y + 27, 'VISIT', K)
        continue
    if typ == 'SQ_FREE':
        text3c(cx, y + 2, 'FREE', K)
        rect(cx - 8, y + 9, 16, 16, PBLUE); dith(cx - 8, y + 17, 16, 8, PBLUE, DBLUE, 0.5); frame(cx - 8, y + 9, 16, 16, K)
        text8(cx - 3, y + 13, 'P', W, DKBLUE)
        text3c(cx, y + 27, 'PARK', K)
        continue
    if typ == 'SQ_GOTOJAIL':
        text3c(cx, y + 2, 'BUSTED', DKRED)
        icon(cx - 10, y + 8, 'ghost', 2) if False else icon(cx - 5, y + 10, 'ghost')
        rect(cx - 13, y + 13, 5, 2, YELLOW); rect(cx + 8, y + 13, 5, 2, YELLOW)
        text3c(cx, y + 23, 'GO TO', K)
        text3c(cx, y + 28, 'JAIL', K)
        continue
    if typ == 'SQ_PROP':
        g = int(grp)
        if side == 0: band(x + 1, y + 1, w - 2, 7, g, True); rect(x + 1, y + 8, w - 2, 1, K)
        elif side == 2: band(x + 1, y + h - 8, w - 2, 7, g, True); rect(x + 1, y + h - 9, w - 2, 1, K)
        elif side == 1: band(x + w - 8, y + 1, 7, h - 2, g, False); rect(x + w - 9, y + 1, 1, h - 2, K)
        else: band(x + 1, y + 1, 7, h - 2, g, False); rect(x + 8, y + 1, 1, h - 2, K)
    ic = SQ_ICON.get(sq)
    lab = l1 if typ not in ('SQ_CHANCE', 'SQ_CHEST') else ('CHANCE' if typ == 'SQ_CHANCE' else 'CHEST')
    if typ == 'SQ_CHANCE':
        qc = [PBLUE, RED, ORANGE][[7, 22, 36].index(sq)]
        if side in (0, 2):
            text8(cx - 3, y + 11 if side == 0 else y + 8, '?', qc, K)
            text3c(cx, y + 26 if side == 0 else y + 2, 'CHNC', K)
        else:
            text8(cx - 3, y + 6, '?', qc, K)
        continue
    if side in (0, 2):
        if side == 0: iy, ty, py = y + 10, y + 21, y + 27
        else: py, ty, iy = y + 2, y + 8, y + 15
        if ic: icon(cx - 5, iy, ic)
        text3c(cx, ty, lab[:4] if typ != 'SQ_CHEST' else 'CHST', K)
        if pr: text3c(cx, py, pr, DKBR)
    else:
        if side == 1: ix, tx = x + 2, x + 13
        else: ix, tx = x + 22, x + 9
        if ic: icon(ix, y + 7, ic)
        text3(tx, y + 5, lab[:3] if typ != 'SQ_CHEST' else 'CHS', K)
        if pr: text3(tx, y + 12, pr, DKBR)

# ---- centre panel background (drawn back by centre_clear)
CX, CY, CW = 34, 38, 180
rect(CX, CY, CW, CW, CREAM)
dith(CX, CY, CW, CW, CREAM, MINT, 0.25)
for i in range(0, CW, 12):                         # a faint board pattern
    dith(CX, CY + i, CW, 1, CREAM, MSHADE, 0.12)
frame(CX + 2, CY + 2, CW - 4, CW - 4, GOLD)
frame(CX + 3, CY + 3, CW - 6, CW - 6, DKBR)

# ---- export
def planes(a, n=5):
    out = bytearray()
    for p in range(n):
        bits = ((a >> p) & 1).astype(np.uint8)
        out += np.packbits(bits, axis=1).tobytes()
    return out
Image.fromarray(rgb[img]).resize((512, 512), Image.NEAREST).save(os.path.join(ROOT, 'build', 'board_preview.png'))

palimg = Image.new('P', (1, 1)); palimg.putpalette(list(rgb.reshape(-1)) + [0] * (768 - 96))
def quant(im, w, h):
    im = im.convert('RGB').resize((w, h), Image.LANCZOS)
    q = im.quantize(palette=palimg, dither=Image.FLOYDSTEINBERG)
    a = np.array(q, np.uint8)
    return a
ban = Image.open(BANNER).convert('RGB')
BW, BH = ban.size
logo = quant(ban.crop((int(BW * 0.232), 0, int(BW * 0.772), int(BH * 0.245))), 160, 24)
masc = quant(ban.crop((int(BW * 0.0), int(BH * 0.03), int(BW * 0.26), int(BH * 0.98))), 48, 64)
Image.fromarray(rgb[logo]).resize((320, 48), Image.NEAREST).save(os.path.join(ROOT, 'build', 'logo_preview.png'))
Image.fromarray(rgb[masc]).resize((96, 128), Image.NEAREST).save(os.path.join(ROOT, 'build', 'mascot_preview.png'))

C, H = [], []
def arr(name, data, typ='unsigned char'):
    C.append('const %s %s[%d] = {' % (typ, name, len(data)))
    for i in range(0, len(data), 32): C.append('  ' + ','.join(str(v) for v in data[i:i + 32]) + ',')
    C.append('};')
    H.append('extern const %s %s[%d];' % (typ, name, len(data)))
arr('game_pal32', PAL, 'unsigned short')
arr('board_img', planes(img))
arr('logo_img', planes(logo)); H.append('#define LOGO_W 160\n#define LOGO_H 24')
arr('mascot_img', planes(masc)); H.append('#define MASCOT_W 48\n#define MASCOT_H 64')
open(os.path.join(OUT, 'boardgfx.c'), 'w').write('/* generated by tools/gen_board.py */\n#include "boardgfx.h"\n' + '\n'.join(C) + '\n')
open(os.path.join(OUT, 'boardgfx.h'), 'w').write('#ifndef BOARDGFX_H\n#define BOARDGFX_H\n' + '\n'.join(H) + '\n#endif\n')
print('board graphics written')
