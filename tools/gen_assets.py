#!/usr/bin/env python3
"""gen_assets.py - Stronkie's Opoly: everything the game needs that is not code.
Writes src/assets.c / src/assets.h:
  fonts (8x8 + 3x5 mini), 10 token sprites + mouse pointer, title picture
  (5 planes, 32 colours), audio samples, two songs (title + in game).
Usage: gen_assets.py <toolkit dir> <banner picture> <outdir>
"""
import math, os, random, struct, sys
import numpy as np
from PIL import Image, ImageDraw
from scipy.cluster.vq import kmeans2
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fonts import font8_bytes, font3_bytes

TK, BANNER, OUT = sys.argv[1], sys.argv[2], sys.argv[3]
H_ = []   # header lines
C_ = []   # c lines

def carr(name, data, typ='unsigned char', chip=False, per=24):
    sec = ' __attribute__((section(".data.chip"),aligned(4)))' if chip else ''
    C_.append('const %s %s[%d]%s = {' % (typ, name, len(data), sec) if not chip else '%s %s[%d]%s = {' % (typ, name, len(data), sec))
    for i in range(0, len(data), per):
        C_.append('  ' + ','.join(str(v) for v in data[i:i + per]) + ',')
    C_.append('};')
    H_.append('extern %s%s %s[%d];' % ('' if chip else 'const ', typ, name, len(data)))

# ------------------------------------------------------------------ fonts
carr('font8', list(font8_bytes()))
carr('font3', list(font3_bytes()))

# ------------------------------------------------------------------ sprites
TOKENS = [
 ('Fluffy Stronkie', [
  ".#........#.....",".w#......#w.....","..#......#......","..########......",".#oooooooo#.....",
  "#oowwoowwoo#....","#oow#oow#oo#....","#oooooooooo#....","#ooo#oo#ooo#....","#oooo##oooo#....",
  ".#oooooooo#.....","..#oo##oo#......","..##.##.##......","................"]),
 ('Baseball', [
  "....####........","..##wwww##......",".#wowwwwow#.....",".#wwowwoww#.....","#wwwowwowww#....",
  "#wwwowwowww#....","#wwwowwowww#....","#wwwowwowww#....",".#wwowwoww#.....",".#wowwwwow#.....",
  "..##wwww##......","....####........","................","................"]),
 ('RC car', [
  "................","....#######.....","...#ow#ww#o#....","..#oo#ww#ooo#...",".############...",
  "#ooooooooooooo#.","#owwooooooowwo#.","#ooooooooooooo#.",".###.......###..","#www#.....#www#.",
  "#w#w#.....#w#w#.",".###.......###..","................","................"]),
 ('Ghost', [
  "....####........","..##oooo##......",".#oooooooo#.....","#oowwoowwoo#....","#oow#oow#oo#....",
  "#oooooooooo#....","#oooo##oooo#....","#oooooooooo#....","#oooooooooo#....","#oooooooooo#....",
  "#oo#oo#oo#o#....",".#.#.#.#.#.#....","................","................"]),
 ('Spaceship', [
  ".....##.........","....#ww#........","....#ww#........","...#owwo#.......","...#oooo#.......",
  "..#oooooo#......","..#oowwoo#......",".#ooowwooo#.....","#oooooooooo#....","#oo#oooo#oo#....",
  "#o#.#oo#.#o#....",".#...##...#.....","....#ww#........",".....##........."]),
 ('Pinball', [
  "....####........","..##wwoo##......",".#wwwooooo#.....",".#wwoooooo#.....","#wwoooooooo#....",
  "#woooooooo##....","#ooooooooo##....","#oooooooo###....",".#ooooooo##.....",".#oooooo###.....",
  "..##o####.......","....####........","................","................"]),
 ('Battleship', [
  "................",".....#..........","....#o#.........","...##o##........","...#ooo#........",
  ".#########......",".#owowowo#......","#############...","#owooooooowo#...",".#ooooooooo#....",
  "..#########.....","................","................","................"]),
 ('Snake', [
  ".......###......","......#ooo#.....","......#ow#o#....",".......#ooo#....",".....##ooo#.....",
  "....#ooo##......","...#oo##........","..#oo#..........","..#oo#..........","...#oo##..#.....",
  "....#ooo##o#....",".....##oooo#....",".......####.....","................"]),
 ('Robot', [
  ".....##.........",".....#w.........","...######.......","..#oooooo#......","..#wo##wo#......",
  "..#oooooo#......","..#o####o#......","...######.......",".#oooooooo#.....","#o#oowwoo#o#....",
  "#o#oooooo#o#....","...#oooo#.......","...#o##o#.......","..##o..o##......"]),
 ('Dice', [
  "oooooooooooo....","owwwwwwwwwwo....","ow##wwww##wo....","ow##wwww##wo....","owwwwwwwwwwo....",
  "owwww##wwwwo....","owwww##wwwwo....","owwwwwwwwwwo....","ow##wwww##wo....","ow##wwww##wo....",
  "owwwwwwwwwwo....","oooooooooooo....","................","................"]),
]
POINTER = ["##..............","#w#.............","#ww#............","#www#...........","#wwww#..........",
           "#wwwww#.........","#wwwwww#........","#wwwwwww#.......","#wwww####.......","#w#ww#..........",
           "##.#ww#.........","....#ww#........",".....##.........","................"]
def sprwords(rows):
    out = []
    for r in rows:
        r = (r + '.' * 16)[:16]
        a = b = 0
        for i, ch in enumerate(r):
            v = {'#': 1, 'w': 2, 'o': 3}.get(ch, 0)
            if v & 1: a |= 0x8000 >> i
            if v & 2: b |= 0x8000 >> i
        out += [a, b]
    return out
tok = []
for name, rows in TOKENS:
    assert len(rows) == 14, name
    tok += sprwords(rows)
carr('token_gfx', tok, 'unsigned short')      # 10 x 14 rows x 2 words
carr('pointer_gfx', sprwords(POINTER), 'unsigned short')
H_.append('#define TOKEN_H 14')
C_.append('const char *const token_names[10] = {' + ','.join('"%s"' % n for n, _ in TOKENS) + '};')
H_.append('extern const char *const token_names[10];')

# ------------------------------------------------------------------ title picture
def c12(rgb):
    r, g, b = [int(round(v / 17.0)) for v in rgb]
    return (min(r, 15) << 8) | (min(g, 15) << 4) | min(b, 15)
W, H = 320, 256
img = np.zeros((H, W), np.uint8)
FIXED = [(0, 0, 0), (255, 255, 255), (255, 204, 0), (17, 17, 51), (255, 120, 60), (120, 200, 255)]
NAVY = 3
img[:, :] = NAVY
ban = Image.open(BANNER).convert('RGB')
bw, bh = ban.size
crop = ban.crop((0, 0, bw, int(bh * 0.795)))          # without the loading bar
cw, ch = crop.size
bh2 = int(round(W * ch / cw))
crop = crop.resize((W, bh2), Image.LANCZOS)
logo = Image.open(os.path.join(TK, 'art', 'stronkiesoft_logo.png')).convert('RGBA')
lw, lh = logo.size
# quantize banner + logo together to the free colours
lrgb = Image.new('RGB', logo.size, (17, 17, 51)); lrgb.paste(logo, mask=logo.split()[3])
pix = np.concatenate([np.asarray(crop).reshape(-1, 3), np.asarray(lrgb).reshape(-1, 3)]).astype(float)
NFREE = 32 - len(FIXED)
np.random.seed(7)
cent, lab = kmeans2(pix, NFREE, minit='++', iter=30, seed=7)
cent = np.clip(cent, 0, 255)
pal = [c12(c) for c in FIXED] + [c12(c) for c in cent]
allc = np.array([[((p >> 8) & 15) * 17, ((p >> 4) & 15) * 17, (p & 15) * 17] for p in pal], float)
def mapimg(a):
    flat = a.reshape(-1, 3).astype(float)
    d = ((flat[:, None, :] - allc[None, :, :]) ** 2).sum(2)
    d[:, NAVY] += 1e9 if False else 0
    return d.argmin(1).reshape(a.shape[0], a.shape[1])
img[0:bh2, :] = mapimg(np.asarray(crop))
img[bh2:bh2 + 2, :] = 2                                   # gold line
TITLE_MENU_Y = bh2 + 10
# the logo at the bottom left (1x), on navy
ly = 256 - lh - 8
lx = 8
la = np.asarray(logo)
lm = mapimg(np.asarray(lrgb))
for y in range(lh):
    for x in range(lw):
        if la[y, x, 3] > 128:
            img[ly + y, lx + x] = lm[y, x]
img[ly - 6:ly - 5, :] = 2
def planes(a, n):
    out = bytearray()
    for p in range(n):
        bits = ((a >> p) & 1).astype(np.uint8)
        out += np.packbits(bits, axis=1).tobytes()
    return out
tp = planes(img, 5)
carr('title_planes', list(tp), 'unsigned char', chip=True, per=40)
carr('title_pal', pal, 'unsigned short')
H_.append('#define TITLE_MENU_Y %d' % TITLE_MENU_Y)
H_.append('#define TITLE_LOGO_Y %d' % ly)
H_.append('#define TITLE_BANNER_H %d' % bh2)
prev = Image.fromarray(allc[img].astype(np.uint8))
prev.save(os.path.join(OUT, 'title_preview.png'))

# ------------------------------------------------------------------ audio samples
def s8(v): return max(-127, min(127, int(round(v))))
sq = [96] * 16 + [-96] * 16
sq25 = [90] * 8 + [-90] * 24
tri = [s8(-110 + 220 * (i / 16)) if i < 16 else s8(110 - 220 * ((i - 16) / 16)) for i in range(32)]
random.seed(3)
kick = []
ph = 0.0
for i in range(1200):
    t = i / 11823.0
    f = 160 * math.exp(-t * 18) + 45
    ph += 2 * math.pi * f / 11823.0
    kick.append(s8(120 * math.sin(ph) * math.exp(-t * 14)))
snare = [s8(random.uniform(-1, 1) * 110 * math.exp(-i / 260.0) + 40 * math.sin(i * 0.35) * math.exp(-i / 120.0)) for i in range(900)]
hat = [s8(random.uniform(-1, 1) * 80 * math.exp(-i / 50.0)) for i in range(240)]
noise = [s8(random.uniform(-1, 1) * 100) for i in range(512)]
silence = [0, 0, 0, 0]
samples = [('smp_square', sq), ('smp_sq25', sq25), ('smp_tri', tri), ('smp_kick', kick), ('smp_snare', snare),
           ('smp_hat', hat), ('smp_noise', noise), ('smp_silence', silence)]
for n, d in samples:
    if len(d) & 1: d.append(0)
    carr(n, [v & 255 for v in d], 'unsigned char', chip=True)
H_.append('#define SMP_LEN_KICK %d' % len(kick))
H_.append('#define SMP_LEN_SNARE %d' % len(snare))
H_.append('#define SMP_LEN_HAT %d' % len(hat))

# ------------------------------------------------------------------ music
NOTES = {'C': 0, 'C#': 1, 'D': 2, 'D#': 3, 'E': 4, 'F': 5, 'F#': 6, 'G': 7, 'G#': 8, 'A': 9, 'A#': 10, 'B': 11}
def note(s):
    if s == '-': return 0
    n, o = s[:-1], int(s[-1])
    return 1 + (o - 1) * 12 + NOTES[n]          # 1..36 (C1..B3)
def seq(text, rows=16):
    out = []
    for tok in text.split():
        n, l = tok.split(':')
        l = int(l)
        out += [note(n)] + [0] * (l - 1)
    assert len(out) % rows == 0, (text, len(out))
    return out
BASS = {'C': ('C1', 'C2'), 'Am': ('A1', 'A2'), 'F': ('F1', 'F2'), 'G': ('G1', 'G2'), 'Em': ('E1', 'E2'), 'Dm': ('D1', 'D2')}
def bassbar(ch):
    a, b = BASS[ch]
    return seq(' '.join('%s:2 %s:2' % (a, b) for _ in range(4)))
def drumbar(fill=False, half=False):
    r = [0] * 16
    for i in (0, 8): r[i] = 1
    for i in (4, 12): r[i] = 2
    for i in (2, 6, 10, 14): r[i] = 3
    if half:
        r = [0] * 16; r[0] = 1; r[8] = 1; r[4] = 3; r[12] = 3
    if fill:
        r[12] = 2; r[13] = 2; r[14] = 2; r[15] = 2
    return r
# song 0: main theme (title + game)
LEAD_A = ["E3:2 G3:2 C3:2 G2:2 E3:2 D3:2 C3:4", "A2:2 C3:2 E3:2 A3:2 G3:4 E3:4",
          "F3:2 A3:2 F3:2 C3:2 D3:2 F3:2 A3:4", "G3:2 F3:2 E3:2 D3:2 B2:4 G2:4",
          "E3:2 G3:2 C3:2 G2:2 E3:2 D3:2 C3:4", "A2:2 C3:2 E3:2 A3:2 B3:2 A3:2 G3:4",
          "F3:2 E3:2 D3:2 C3:2 G3:4 B2:4", "D3:4 B2:4 G2:4 -:4"]
LEAD_B = ["A3:4 G3:2 F3:2 E3:4 F3:4", "G3:4 F3:2 E3:2 D3:8",
          "E3:2 G3:2 B3:2 G3:2 E3:2 G3:2 B3:4", "A3:4 E3:2 C3:2 A2:8",
          "F3:2 G3:2 A3:4 G3:2 F3:2 E3:4", "D3:2 E3:2 F3:4 G3:4 B2:4",
          "C3:2 E3:2 G3:2 C3:2 E3:2 G3:2 A3:2 G3:2", "F3:2 D3:2 B2:2 D3:2 G3:4 -:4"]
CH_A = ['C', 'Am', 'F', 'G', 'C', 'Am', 'F', 'G']
CH_B = ['F', 'G', 'Em', 'Am', 'F', 'G', 'C', 'G']
lead = sum([seq(b) for b in LEAD_A + LEAD_B], [])
bass = sum([bassbar(c) for c in CH_A + CH_B], [])
drums = sum([drumbar(fill=(i % 8 == 7)) for i in range(16)], [])
# song 1: calm in-game loop (softer, half-time drums, slower)
LEAD_G = ["C3:4 E3:4 G3:4 E3:4", "A2:4 C3:4 E3:8", "F2:4 A2:4 C3:4 A2:4", "G2:4 B2:4 D3:8",
          "C3:4 E3:4 G3:4 A3:4", "G3:4 E3:4 C3:8", "F3:4 E3:4 D3:4 C3:4", "B2:4 D3:4 G2:8"]
CH_G = ['C', 'Am', 'F', 'G', 'C', 'Am', 'F', 'G']
lead1 = sum([seq(b) for b in LEAD_G], [])
bass1 = sum([seq('%s:8 %s:8' % BASS[c]) for c in CH_G], [])
drums1 = sum([drumbar(half=True) for i in range(8)], [])
for nm, d in [('song0_lead', lead), ('song0_bass', bass), ('song0_drums', drums),
              ('song1_lead', lead1), ('song1_bass', bass1), ('song1_drums', drums1)]:
    carr(nm, d)
H_.append('#define SONG0_ROWS %d' % len(lead))
H_.append('#define SONG1_ROWS %d' % len(lead1))
assert len(lead) == len(bass) == len(drums) and len(lead1) == len(bass1) == len(drums1)

open(os.path.join(OUT, 'assets.c'), 'w').write('/* generated by tools/gen_assets.py - do not edit */\n#include "assets.h"\n' + '\n'.join(C_) + '\n')
open(os.path.join(OUT, 'assets.h'), 'w').write('/* generated by tools/gen_assets.py */\n#ifndef ASSETS_H\n#define ASSETS_H\n' + '\n'.join(H_) + '\n#endif\n')
print('assets: title banner %d lines, %d colours' % (bh2, len(pal)))
