#!/usr/bin/env python3
"""gen_v3.py - Stronkie's Opoly V0.3 graphics (needs gen_board.py: icons, palette, painted board).
Writes src/v3gfx.c / .h:
  tile_img[40]   64x80 street tiles for the camera view (full names, 2x icon, price)
  pic_img[40]    64x48 pictures of every square (a little scene + 3x icon)
  over_img       the tilted board, 320x184 (index 16 = copper sky shows through)
  over_pos[40]   where each square's centre is on the tilted board (x, y)
Usage: gen_v3.py <banner.png> <outdir>"""
import os, sys, re
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
OUT = sys.argv[2]
sys.argv = [sys.argv[0], sys.argv[1], OUT]
sys.path.insert(0, HERE)
import gen_board as gb                      # paints the V0.2 board (gb.img) and writes boardgfx.c
from fonts import F8

K, W = 0, 1
P = gb
BAYER = gb.BAYER
SKY = 16                                     # copper gradient index: never used in pictures

class Canvas:
    def __init__(s, w, h, c=0):
        s.w, s.h = w, h; s.a = np.full((h, w), c, np.uint8)
    def px(s, x, y, c):
        if 0 <= x < s.w and 0 <= y < s.h: s.a[y, x] = c
    def rect(s, x, y, w, h, c): s.a[max(0, y):max(0, y + h), max(0, x):max(0, x + w)] = c
    def frame(s, x, y, w, h, c):
        s.rect(x, y, w, 1, c); s.rect(x, y + h - 1, w, 1, c); s.rect(x, y, 1, h, c); s.rect(x + w - 1, y, 1, h, c)
    def dith(s, x, y, w, h, c1, c2, t):
        for yy in range(y, y + h):
            for xx in range(x, x + w):
                s.px(xx, yy, c2 if BAYER[yy & 3, xx & 3] < t else c1)
    def text8(s, x, y, txt, c, sh=None):
        for ch in txt.upper():
            g = F8.get(ch, F8['?'])
            for r, row in enumerate(g):
                for cc, b in enumerate(row):
                    if b == '#':
                        if sh is not None: s.px(x + cc + 1, y + r + 1, sh)
            for r, row in enumerate(g):
                for cc, b in enumerate(row):
                    if b == '#': s.px(x + cc, y + r, c)
            x += 8
    def text8c(s, cx, y, txt, c, sh=None):
        w = len(txt) * 8 - 1
        s.text8(cx - w // 2, y, txt, c, sh)
    def icon(s, x, y, name, scale):
        for r, row in enumerate(gb.ICONS[name]):
            for c, ch in enumerate((row + '.' * 10)[:10]):
                if ch != '.':
                    s.rect(x + c * scale, y + r * scale, scale, scale, gb.CMAP[ch])

# names on the tiles: at most 3 lines of 8 characters
NAMES = {0: ['START'], 1: ['BASEBALL', 'DUGOUT'], 2: ['STRONKIE', 'CHEST'], 3: ['RC PIT', 'LANE'], 4: ['DEV', 'TYCOON', 'TAX'],
 5: ['RC CUP', 'CIRCUIT', 'STATION'], 6: ['SUMMER', 'STADIUM'], 7: ['CHANCE'], 8: ['RUMMY', 'TILES', 'CAFE'], 9: ['TABLETOP', 'TAVERN'],
 10: ['GHOST', 'TRAP', 'JAIL'], 11: ['GHOST', 'ZAPPERS', 'ALLEY'], 12: ['GZ POWER', 'PLANT'], 13: ['SPOOK C.', 'HAUNTED', 'HOUSE'],
 14: ['PINBALL', 'PALACE'], 15: ['SHUTTLE', 'PORT'], 16: ['SNAKE', 'GARDEN'], 17: ['STRONKIE', 'CHEST'], 18: ['PIPE', 'PANIC', 'ALLEY'],
 19: ['ROBOT', 'FACTORY'], 20: ['FREE', 'PARKING'], 21: ['BATTLE-', 'SHIP', 'HARBOUR'], 22: ['CHANCE'], 23: ['SLOT', 'MACHINE', 'CASINO'],
 24: ['SPOOK', 'CITY', 'TOWER'], 25: ['TIME', 'ARCADE', 'EXPRESS'], 26: ['SPACE', 'TRADER', 'STATION'], 27: ['DEV', 'TYCOON', 'TOWER'],
 28: ['WATER', 'WORKS'], 29: ['TIME', 'ARCADE'], 30: ['BUSTED!'], 31: ['WORLD OF', 'STRONKIE', 'CASTLE'], 32: ['SUMMER', 'GAMES', 'ARENA'],
 33: ['STRONKIE', 'CHEST'], 34: ['STRONKIE', 'SOFT HQ'], 35: ['BATTLE-', 'SHIP', 'FERRY'], 36: ['CHANCE'], 37: ['UNIVERSE', 'PLAZA'],
 38: ['JACKPOT', 'TAX'], 39: ['CHAMP-', "ION'S", 'ROW']}
ICON = dict(gb.SQ_ICON); ICON.update({0: 'mascot', 10: 'ghost', 20: 'car', 30: 'ghost', 7: None, 22: None, 36: None})
SCENE = {}
for s in (10, 11, 12, 13, 24, 30): SCENE[s] = 'night'
for s in (1, 3, 5, 6, 16, 18, 20, 28, 32, 0): SCENE[s] = 'day'
for s in (2, 4, 7, 8, 9, 14, 17, 22, 23, 27, 33, 34, 36, 38, 39): SCENE[s] = 'indoor'
for s in (21, 35): SCENE[s] = 'water'
for s in (15, 25, 26, 29, 37): SCENE[s] = 'space'
for s in (19, 31): SCENE[s] = 'day'

TW, TH = 64, 80
def tile(sq):
    typ, grp, price = gb.SQ[sq][0], gb.SQ[sq][1], gb.SQ[sq][2]
    c = Canvas(TW, TH, P.CREAM)
    c.dith(1, TH // 2, TW - 2, TH // 2 - 1, P.CREAM, P.MINT, 0.3)
    c.rect(1, 1, TW - 2, 1, W); c.rect(1, 1, 1, TH - 2, W)
    c.rect(1, TH - 2, TW - 2, 1, P.MSHADE); c.rect(TW - 2, 1, 1, TH - 2, P.MSHADE)
    c.frame(0, 0, TW, TH, K)
    y = 5
    if typ == 'SQ_PROP':
        g = int(grp)
        c.rect(1, 1, TW - 2, 12, gb.GROUP[g]); c.dith(1, 1, TW - 2, 3, gb.GROUP[g], gb.GROUP_LIGHT[g], 0.5)
        c.rect(1, 12, TW - 2, 1, gb.GROUP_DARK[g]); c.rect(1, 13, TW - 2, 1, K)
        y = 16
    elif typ in ('SQ_STATION', 'SQ_UTIL'):
        c.rect(1, 1, TW - 2, 12, P.SLATE); c.rect(1, 13, TW - 2, 1, K); y = 16
    elif typ in ('SQ_CHANCE',):
        c.rect(1, 1, TW - 2, 12, P.PBLUE); c.rect(1, 13, TW - 2, 1, K); y = 16
    elif typ == 'SQ_CHEST':
        c.rect(1, 1, TW - 2, 12, P.ORANGE); c.rect(1, 13, TW - 2, 1, K); y = 16
    elif typ == 'SQ_TAX':
        c.rect(1, 1, TW - 2, 12, P.DKRED); c.rect(1, 13, TW - 2, 1, K); y = 16
    names = NAMES[sq]
    for i, n in enumerate(names):
        c.text8c(TW // 2, y + i * 9, n, K)
    iy = y + 3 * 9 + 2 if len(names) == 3 else y + len(names) * 9 + 6
    ic = ICON.get(sq)
    if typ in ('SQ_GO', 'SQ_JAIL', 'SQ_FREE', 'SQ_GOTOJAIL'):
        if sq == 0:
            c.text8c(TW // 2, 22, '+200', P.DKGRN)
            for dx, dy in ((1, 1), (0, 0)): c.text8c(TW // 2 + dx, 36 + dy, 'GO!', P.DKRED if dx else P.RED)
            c.rect(10, 52, 44, 4, P.RED)
            for i in range(6): c.rect(8 - i + 2, 54 - i, 2, 2 * i + 1, P.RED) if False else c.rect(10 - i, 54 - i, 1, 2 * i + 1, P.RED)
            c.icon(22, 60, 'mascot', 2) if False else None
        elif sq == 10:
            c.rect(14, 36, 36, 34, P.ORANGE); c.dith(14, 52, 36, 18, P.ORANGE, P.BROWN, 0.4); c.frame(14, 36, 36, 34, K)
            c.icon(22, 42, 'ghost', 2)
            for i in range(6): c.rect(17 + i * 6, 37, 2, 32, P.DSLATE)
        elif sq == 20:
            c.rect(16, 28, 32, 32, P.PBLUE); c.dith(16, 44, 32, 16, P.PBLUE, P.DBLUE, 0.5); c.frame(16, 28, 32, 32, K)
            c.text8c(32, 40, 'P', W, P.DKBLUE)
            c.icon(22, 62, 'car', 2) if False else None
        else:
            c.icon(17, 26, 'ghost', 3)
            c.text8c(TW // 2, 62, 'TO JAIL', P.DKRED)
        return c.a
    if typ == 'SQ_CHANCE':
        c.text8(TW // 2 - 4, 40, '?', P.PBLUE, K); c.rect(28, 38, 0, 0, 0)
        for dx in range(2):
            for dy in range(2): pass
        big = Canvas(8, 8)
        g = F8['?']
        for r, row in enumerate(g):
            for cc, b in enumerate(row):
                if b == '#': c.rect(16 + cc * 4 + 2, 34 + r * 4 + 2, 4, 4, K)
        for r, row in enumerate(g):
            for cc, b in enumerate(row):
                if b == '#': c.rect(16 + cc * 4, 34 + r * 4, 4, 4, [P.PBLUE, P.RED, P.ORANGE][[7, 22, 36].index(sq)])
        return c.a
    if ic:
        c.icon(TW // 2 - 10, iy, ic, 2)
    if price != '0' and typ in ('SQ_PROP', 'SQ_STATION', 'SQ_UTIL', 'SQ_TAX'):
        txt = price
        w = len(txt) * 8 + 10
        x0 = TW // 2 - w // 2
        c.rect(x0 + 1, 68, 7, 9, K); c.rect(x0, 69, 9, 7, K); c.rect(x0 + 1, 69, 7, 7, P.GOLD); c.px(x0 + 2, 70, P.PYEL)
        c.text8(x0 + 11, 68, txt, P.DKBR)
    return c.a

PW, PH = 64, 48
def picture(sq):
    c = Canvas(PW, PH, 0)
    sc = SCENE.get(sq, 'day')
    rng = np.random.RandomState(sq)
    if sc == 'day':
        for y in range(34):
            c.dith(0, y, PW, 1, P.LBLU2, P.LBLUE, y / 34)
        for cx, cy in ((12, 8), (44, 12)):
            c.rect(cx - 6, cy, 14, 4, W); c.rect(cx - 3, cy - 2, 8, 2, W)
        c.rect(0, 34, PW, 14, P.GREEN); c.dith(0, 40, PW, 8, P.GREEN, P.DKGRN, 0.4); c.rect(0, 34, PW, 1, P.LGRN)
    elif sc == 'night':
        c.rect(0, 0, PW, 36, P.DKBLUE); c.dith(0, 18, PW, 18, P.DKBLUE, P.DBLUE, 0.35)
        for i in range(14): c.px(rng.randint(0, PW), rng.randint(0, 30), W if i % 3 else P.PYEL)
        c.rect(50, 5, 7, 7, P.PYEL); c.rect(52, 4, 5, 2, P.DKBLUE); c.rect(53, 6, 4, 4, P.DKBLUE)
        c.rect(0, 36, PW, 12, P.DSLATE); c.dith(0, 36, PW, 12, P.DSLATE, P.SLATE, 0.3)
    elif sc == 'indoor':
        c.rect(0, 0, PW, 34, P.WOOD); c.dith(0, 0, PW, 34, P.WOOD, P.LWOOD, 0.25)
        for x in range(0, PW, 16): c.rect(x, 0, 1, 34, P.DKBR)
        c.rect(0, 34, PW, 14, P.DKRED); c.dith(0, 34, PW, 14, P.DKRED, P.PRED, 0.3); c.rect(0, 34, PW, 1, K)
    elif sc == 'water':
        for y in range(30): c.dith(0, y, PW, 1, P.LBLU2, P.LBLUE, y / 30)
        c.rect(0, 30, PW, 18, P.PBLUE); c.dith(0, 34, PW, 14, P.PBLUE, P.DBLUE, 0.45)
        for x in range(0, PW, 8): c.rect(x + (rng.randint(0, 4)), 32 + rng.randint(0, 12), 4, 1, W)
    else:   # space
        c.rect(0, 0, PW, PH, K)
        for i in range(30): c.px(rng.randint(0, PW), rng.randint(0, PH), [W, P.LBLU2, P.PYEL][i % 3])
        c.rect(4, 30, 14, 14, P.PINK); c.dith(4, 30, 14, 14, P.PINK, P.DKRED, 0.4); c.frame(4, 30, 14, 14, K)
    ic = ICON.get(sq)
    typ = gb.SQ[sq][0]
    if typ == 'SQ_CHANCE':
        g = F8['?']
        for r, row in enumerate(g):
            for cc, b in enumerate(row):
                if b == '#':
                    c.rect(18 + cc * 4 + 2, 8 + r * 4 + 2, 4, 4, K);
        for r, row in enumerate(g):
            for cc, b in enumerate(row):
                if b == '#': c.rect(18 + cc * 4, 8 + r * 4, 4, 4, P.PYEL)
    elif ic:
        # shadow + 3x icon
        c.dith(17, 42, 30, 4, c.a[44, 20], K, 0.5)
        c.icon(17, 12, ic, 3)
    if typ == 'SQ_PROP':
        g = int(gb.SQ[sq][1])
        c.rect(0, 0, PW, 3, gb.GROUP[g])
    c.frame(0, 0, PW, PH, K)
    return c.a

def planes(a, n=5):
    out = bytearray()
    for p in range(n):
        out += np.packbits(((a >> p) & 1).astype(np.uint8), axis=1).tobytes()
    return out

# ---- the tilted board
OW, OH = 320, 184
board = gb.img.copy()
board[board == SKY] = P.DKBR                 # keep index 16 free for the sky
board[56:80, 48:208] = gb.logo                # the sign and the mascot in the middle of the board
for r, row in enumerate(gb.TOKENS_ART if hasattr(gb, 'TOKENS_ART') else []): pass
_m = Canvas(64, 64, 0); _m.a = board
_m.w, _m.h = 256, 256
_m.icon(103, 104, 'mascot', 5)
ov = np.full((OH, OW), SKY, np.uint8)
TOP, BOT, Y0, Y1, PWR = 210, 316, 18, 176, 0.72
def row_geo(j):
    t = (j - Y0) / (Y1 - Y0)
    w = TOP + (BOT - TOP) * t
    v = 256 * (t ** (1 / PWR)) if t > 0 else 0
    return w, v
for j in range(Y0, Y1):
    w, v = row_geo(j)
    vi = min(255, int(v))
    x0 = 160 - w / 2
    for i in range(int(x0), int(x0 + w)):
        u = (i - x0) / w * 256
        ov[j, i] = board[vi, min(255, int(u))]
# the board edge (thickness)
for j in range(Y1, Y1 + 6):
    w = BOT
    ov[j, int(160 - w / 2):int(160 + w / 2)] = P.DKBR if j > Y1 + 1 else K
pos = []
for sq in range(40):
    x, y, w, h = gb.sqrect(sq)
    u, v = x + w / 2, y + h / 2
    t = (v / 256) ** PWR
    j = Y0 + t * (Y1 - Y0)
    rw = TOP + (BOT - TOP) * t
    pos.append((int(160 + (u - 128) / 256 * rw), int(j)))
Image.fromarray(gb.rgb[np.where(ov == SKY, 12, ov)]).resize((640, 368), Image.NEAREST).save(os.path.join(ROOT, 'build', 'over_preview.png'))

tiles = [tile(s) for s in range(40)]
pics = [picture(s) for s in range(40)]
strip = np.concatenate(tiles[:10], axis=1)
Image.fromarray(gb.rgb[strip]).resize((strip.shape[1] * 2, 160), Image.NEAREST).save(os.path.join(ROOT, 'build', 'tiles_preview.png'))
pstrip = np.concatenate(pics[:10], axis=1)
Image.fromarray(gb.rgb[pstrip]).resize((pstrip.shape[1] * 2, 96), Image.NEAREST).save(os.path.join(ROOT, 'build', 'pics_preview.png'))

C, H = [], []
def arr(name, data, typ='unsigned char'):
    C.append('const %s %s[%d] __attribute__((aligned(4))) = {' % (typ, name, len(data)))
    for i in range(0, len(data), 40): C.append('  ' + ','.join(str(v) for v in data[i:i + 40]) + ',')
    C.append('};')
    H.append('extern const %s %s[%d];' % (typ, name, len(data)))
strip = np.concatenate(tiles + tiles[:6], axis=1)
arr('strip_img', planes(strip)); H.append('#define TILE_W 64\n#define TILE_H 80\n#define STRIP_ROWB %d\n#define STRIP_PLANE (STRIP_ROWB * 80L)' % (strip.shape[1] // 8))
arr('pic_img', b''.join(planes(p) for p in pics)); H.append('#define PIC_W 64\n#define PIC_H 48\n#define PIC_BYTES (8 * 48 * 5)')
arr('over_img', planes(ov)); H.append('#define OVER_W 320\n#define OVER_H %d' % OH)
arr('over_pos', [v for p in pos for v in p], 'short')
open(os.path.join(OUT, 'v3gfx.c'), 'w').write('/* generated by tools/gen_v3.py */\n#include "v3gfx.h"\n' + '\n'.join(C) + '\n')
open(os.path.join(OUT, 'v3gfx.h'), 'w').write('#ifndef V3GFX_H\n#define V3GFX_H\n' + '\n'.join(H) + '\n#endif\n')
print('v3 graphics written')
