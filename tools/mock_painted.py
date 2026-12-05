#!/usr/bin/env python3
"""mock_painted.py - mockup of the Stronkie's Opoly game screen in the painted look.
Everything is painted at 4x (soft light, shadows, wood, paper, metal), scaled down to
320x256 and reduced to 32 Amiga colours; the text is put on afterwards as crisp pixels.
Usage: mock_painted.py banner.png out.png"""
import sys, math
import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont, ImageChops

BANNER, OUT = sys.argv[1], sys.argv[2]
S = 4
W, H = 320 * S, 256 * S
rng = np.random.default_rng(7)
SERIF = '/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf'
SANS_C = '/usr/share/fonts/truetype/dejavu/DejaVuSansCondensed-Bold.ttf'


def noise(w, h, blur=1.5, amp=1.0):
    n = Image.fromarray((rng.random((h, w)) * 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(blur))
    a = np.asarray(n).astype(float) / 255.0 - 0.5
    return a * amp


def wood(w, h, base=(120, 70, 35), dark=(70, 38, 18), vertical=False):
    y = np.arange(h)[:, None].astype(float)
    x = np.arange(w)[None, :].astype(float)
    n = noise(w, h, 6, 1) * 30
    if vertical:
        x, y = y.T, x.T
    t = (np.sin((y + n + np.sin(x / 90.0) * 12) / 7.0) + 1) / 2
    t = t ** 3
    fine = noise(w, h, 0.8, 1) * 0.25
    c = np.array(base)[None, None, :] * (1 - t[..., None] * 0.45) + np.array(dark)[None, None, :] * (t[..., None] * 0.45)
    c = c * (1 + fine[..., None] * 0.6)
    return Image.fromarray(np.clip(c, 0, 255).astype(np.uint8))


def paper(w, h, base=(244, 234, 208)):
    n = noise(w, h, 1.0, 1) * 18 + noise(w, h, 8, 1) * 14
    c = np.array(base)[None, None, :] + n[..., None]
    yy, xx = np.mgrid[0:h, 0:w]
    v = 1 - 0.12 * (((xx - w / 2) / (w / 2)) ** 2 + ((yy - h / 2) / (h / 2)) ** 2)
    c = c * v[..., None]
    return Image.fromarray(np.clip(c, 0, 255).astype(np.uint8))


def vgrad(w, h, top, bot):
    t = np.linspace(0, 1, h)[:, None, None]
    c = np.array(top)[None, None, :] * (1 - t) + np.array(bot)[None, None, :] * t
    return Image.fromarray(np.repeat(c, w, 1).astype(np.uint8))


def shadow(img, mask, off=(6, 8), blur=8, alpha=150):
    sh = Image.new('L', img.size, 0)
    off = (int(off[0]), int(off[1]))
    sh.paste(mask, off, mask)
    sh = sh.filter(ImageFilter.GaussianBlur(blur)).point(lambda v: v * alpha // 255)
    img.paste((20, 10, 5), (0, 0), sh)


def rrect_mask(size, box, r):
    m = Image.new('L', size, 0)
    ImageDraw.Draw(m).rounded_rectangle(box, r, fill=255)
    return m


def shaded_blob(img, mask, light=(255, 255, 255), dark=(0, 0, 0), lx=0.3, ly=0.25, spec=True):
    """fill a mask with a soft 3D look: lit top-left, dark bottom-right, specular spot"""
    bb = mask.getbbox()
    if not bb:
        return
    x0, y0, x1, y1 = bb
    w, h = x1 - x0, y1 - y0
    yy, xx = np.mgrid[0:h, 0:w]
    cx, cy = w * lx, h * ly
    d = np.sqrt(((xx - cx) / w) ** 2 + ((yy - cy) / h) ** 2)
    t = np.clip(d / 1.0, 0, 1)
    c = np.array(light)[None, None, :] * (1 - t[..., None]) + np.array(dark)[None, None, :] * t[..., None]
    if spec:
        s = np.exp(-(((xx - cx) / (w * 0.12)) ** 2 + ((yy - cy) / (h * 0.10)) ** 2))
        c = c + s[..., None] * 120
    tile = Image.fromarray(np.clip(c, 0, 255).astype(np.uint8))
    img.paste(tile, (x0, y0), mask.crop(bb))


def ellipse_mask(size, box):
    m = Image.new('L', size, 0)
    ImageDraw.Draw(m).ellipse(box, fill=255)
    return m


# ------------------------------------------------------------------ the scene
img = Image.new('RGB', (W, H))
ban = Image.open(BANNER).convert('RGB')

# room behind the table: dark green striped wallpaper, picture rail, warm lamp light
wall = vgrad(W, 60 * S, (40, 62, 50), (22, 34, 28))
wa = np.asarray(wall).astype(float)
xx = np.arange(W)[None, :, None]
stripe = (np.sin(xx / (5.0 * S) * math.pi) > 0.6) * 0.10
wa = wa * (1 + stripe) * (1 + noise(W, 60 * S, 1.2, 1)[..., None] * 0.15)
img.paste(Image.fromarray(np.clip(wa, 0, 255).astype(np.uint8)), (0, 0))
rail = vgrad(W, 3 * S, (150, 100, 50), (70, 40, 15))
img.paste(rail, (0, 46 * S))
glow = Image.new('L', (W, 60 * S), 0)
ImageDraw.Draw(glow).ellipse((W * 0.5, -60 * S, W * 1.05, 50 * S), fill=70)
glow = glow.filter(ImageFilter.GaussianBlur(30 * S // 4))
img.paste((120, 100, 60), (0, 0), glow.point(lambda v: v // 2))
# the table
tab = wood(W, (186 - 52) * S, (138, 82, 40), (78, 42, 20))
light = vgrad(W, tab.height, (255, 230, 190), (90, 60, 40))
tab = ImageChops.multiply(tab, light.point(lambda v: min(255, v + 60)))
img.paste(tab, (0, 52 * S))
# table edge
edge = vgrad(W, 6 * S, (110, 62, 30), (40, 20, 10))
img.paste(edge, (0, 52 * S))

def draw_icon(icon, cx, cy, U):
    if icon == 'ball':
        mm = ellipse_mask(img.size, (cx - 11 * U, cy - 11 * U, cx + 11 * U, cy + 11 * U))
        shadow(img, mm, (3 * U, 4 * U), 3 * U, 120)
        shaded_blob(img, mm, (255, 255, 250), (170, 160, 150))
        d = ImageDraw.Draw(img)
        d.arc((cx - 20 * U, cy - 11 * U, cx - 3 * U, cy + 11 * U), -50, 50, fill=(200, 30, 30), width=max(1, int(U)))
        d.arc((cx + 3 * U, cy - 11 * U, cx + 20 * U, cy + 11 * U), 130, 230, fill=(200, 30, 30), width=max(1, int(U)))
    elif icon == 'chest':
        mm = rrect_mask(img.size, (cx - 14 * U, cy - 6 * U, cx + 14 * U, cy + 10 * U), 2 * U)
        shadow(img, mm, (3 * U, 4 * U), 3 * U, 130)
        bx0, by0 = int(cx - 14 * U), int(cy - 6 * U)
        w2 = wood(int(28 * U), int(16 * U), (150, 90, 40), (90, 50, 20))
        img.paste(w2, (bx0, by0), mm.crop((bx0, by0, bx0 + w2.width, by0 + w2.height)))
        lid = Image.new('L', img.size, 0)
        ImageDraw.Draw(lid).chord((cx - 14 * U, cy - 16 * U, cx + 14 * U, cy + 4 * U), 180, 360, fill=255)
        shaded_blob(img, lid, (190, 120, 60), (90, 50, 20), spec=False)
        d = ImageDraw.Draw(img)
        for bx in (cx - 9 * U, cx + 7 * U):
            gm = Image.new('L', img.size, 0)
            ImageDraw.Draw(gm).rectangle((bx, cy - 12 * U, bx + 2 * U, cy + 10 * U), fill=255)
            shaded_blob(img, gm, (255, 230, 120), (150, 100, 20))
        lk = rrect_mask(img.size, (cx - 3 * U, cy - 4 * U, cx + 3 * U, cy + 3 * U), U)
        shaded_blob(img, lk, (255, 235, 140), (160, 110, 20))
    elif icon == 'car':
        body = Image.new('L', img.size, 0)
        dd = ImageDraw.Draw(body)
        dd.rounded_rectangle((cx - 16 * U, cy - 2 * U, cx + 16 * U, cy + 7 * U), 3 * U, fill=255)
        dd.polygon([(cx - 8 * U, cy - 2 * U), (cx - 4 * U, cy - 9 * U), (cx + 6 * U, cy - 9 * U), (cx + 10 * U, cy - 2 * U)], fill=255)
        shadow(img, body, (3 * U, 5 * U), 3 * U, 130)
        shaded_blob(img, body, (255, 120, 100), (130, 10, 10))
        win = Image.new('L', img.size, 0)
        ImageDraw.Draw(win).polygon([(cx - 6 * U, cy - 3 * U), (cx - 3 * U, cy - 8 * U), (cx + 5 * U, cy - 8 * U), (cx + 8 * U, cy - 3 * U)], fill=255)
        shaded_blob(img, win, (220, 240, 255), (60, 90, 130))
        for wx in (cx - 9 * U, cx + 9 * U):
            wm = ellipse_mask(img.size, (wx - 4 * U, cy + 3 * U, wx + 4 * U, cy + 11 * U))
            shaded_blob(img, wm, (120, 120, 120), (10, 10, 10))
    elif icon == 'mug':
        mm = rrect_mask(img.size, (cx - 9 * U, cy - 9 * U, cx + 7 * U, cy + 11 * U), 2 * U)
        shadow(img, mm, (3 * U, 4 * U), 3 * U, 130)
        shaded_blob(img, mm, (255, 220, 110), (170, 100, 10), lx=0.25)
        d = ImageDraw.Draw(img)
        d.arc((cx + 3 * U, cy - 5 * U, cx + 15 * U, cy + 7 * U), -90, 90, fill=(200, 140, 40), width=max(1, int(2 * U)))
        foam = Image.new('L', img.size, 0)
        ImageDraw.Draw(foam).ellipse((cx - 11 * U, cy - 14 * U, cx + 9 * U, cy - 5 * U), fill=255)
        shaded_blob(img, foam, (255, 255, 255), (200, 200, 190))
    elif icon == 'ghost':
        gm = Image.new('L', img.size, 0)
        dg = ImageDraw.Draw(gm)
        dg.ellipse((cx - 11 * U, cy - 15 * U, cx + 11 * U, cy + 5 * U), fill=255)
        dg.rectangle((cx - 11 * U, cy - 5 * U, cx + 11 * U, cy + 10 * U), fill=255)
        for k in range(4):
            dg.ellipse((cx - 11 * U + k * 6 * U - S, cy + 7 * U, cx - 11 * U + k * 6 * U + 5 * U, cy + 13 * U), fill=255)
        shadow(img, gm, (3 * U, 5 * U), 4 * U, 110)
        shaded_blob(img, gm, (255, 255, 255), (150, 160, 200))
        d = ImageDraw.Draw(img)
        for ex in (cx - 6 * U, cx + 2 * U):
            d.ellipse((ex, cy - 7 * U, ex + 4 * U, cy - 2 * U), fill=(20, 20, 40))
        d.ellipse((cx - 3 * U, cy + 0 * U, cx + 3 * U, cy + 4 * U), fill=(40, 20, 40))



# -------- the street tiles (5 visible, 64 px each)
TILES = [
    ('brown', (120, 72, 40), 'Baseball', 'Dugout', '60', 'ball'),
    ('chest', None, 'Stronkie', 'Chest', '', 'chest'),
    ('station', (40, 40, 48), 'RC Pit', 'Lane', '200', 'car'),
    ('lblue', (110, 190, 235), 'Tabletop', 'Tavern', '120', 'mug'),
    ('pink', (230, 90, 160), 'Ghost Z.', 'Alley', '140', 'ghost'),
]
ty0, th = 100 * S, 76 * S
for i, (kind, band, l1, l2, price, icon) in enumerate(TILES):
    x0 = i * 64 * S + 3 * S
    tw = 58 * S
    box = (x0, ty0, x0 + tw, ty0 + th)
    m = rrect_mask(img.size, box, 5 * S)
    shadow(img, m, (5 * S, 6 * S), 7 * S, 170)
    pap = paper(tw, th)
    img.paste(pap, (x0, ty0), m.crop(box))
    # colour band with gloss
    if band:
        bm = rrect_mask(img.size, (x0 + 3 * S, ty0 + 3 * S, x0 + tw - 3 * S, ty0 + 13 * S), 2 * S)
        top = tuple(min(255, int(c * 1.35 + 30)) for c in band)
        bot = tuple(int(c * 0.65) for c in band)
        g = vgrad(tw, 10 * S, top, bot)
        img.paste(g, (x0 + 3 * S, ty0 + 3 * S), bm.crop((x0 + 3 * S, ty0 + 3 * S, x0 + 3 * S + tw, ty0 + 13 * S)))
    draw_icon(icon, x0 + tw // 2, ty0 + 48 * S, S)

# selected tile glow (the middle one)
sel = rrect_mask(img.size, (2 * 64 * S + 1 * S, ty0 - 2 * S, 3 * 64 * S - 1 * S, ty0 + th + 2 * S), 6 * S)
inner = rrect_mask(img.size, (2 * 64 * S + 3 * S, ty0, 3 * 64 * S - 3 * S, ty0 + th), 5 * S)
ring = ImageChops.subtract(sel, inner).filter(ImageFilter.GaussianBlur(S))
img.paste((255, 210, 80), (0, 0), ring)

# -------- metal tokens standing on the table, above their tiles
def token_hat(cx, base):
    hm = Image.new('L', img.size, 0)
    d = ImageDraw.Draw(hm)
    d.ellipse((cx - 13 * S, base - 5 * S, cx + 13 * S, base + 3 * S), fill=255)
    d.rounded_rectangle((cx - 8 * S, base - 26 * S, cx + 8 * S, base), 2 * S, fill=255)
    return hm

def token_dog(cx, base):
    m = Image.new('L', img.size, 0)
    d = ImageDraw.Draw(m)
    d.ellipse((cx - 12 * S, base - 14 * S, cx + 8 * S, base - 2 * S), fill=255)
    d.ellipse((cx + 2 * S, base - 22 * S, cx + 14 * S, base - 10 * S), fill=255)
    d.rectangle((cx - 10 * S, base - 6 * S, cx - 6 * S, base), fill=255)
    d.rectangle((cx + 2 * S, base - 6 * S, cx + 6 * S, base), fill=255)
    d.ellipse((cx - 14 * S, base - 3 * S, cx + 12 * S, base + 3 * S), fill=255)
    return m

def token_ship(cx, base):
    m = Image.new('L', img.size, 0)
    d = ImageDraw.Draw(m)
    d.polygon([(cx - 15 * S, base - 8 * S), (cx + 15 * S, base - 8 * S), (cx + 10 * S, base), (cx - 10 * S, base)], fill=255)
    d.rectangle((cx - 6 * S, base - 16 * S, cx + 4 * S, base - 8 * S), fill=255)
    d.rectangle((cx - 2 * S, base - 24 * S, cx + 1 * S, base - 16 * S), fill=255)
    d.ellipse((cx - 16 * S, base - 3 * S, cx + 16 * S, base + 3 * S), fill=255)
    return m

LANE = 97 * S
def stand_token(icon, cx, col, U):
    sh = Image.new('L', img.size, 0)
    ImageDraw.Draw(sh).ellipse((cx - 15 * U, LANE - 3 * U, cx + 18 * U, LANE + 4 * U), fill=210)
    img.paste((25, 12, 5), (0, 0), sh.filter(ImageFilter.GaussianBlur(3 * S)))
    base = ellipse_mask(img.size, (cx - 15 * U, LANE - 6 * U, cx + 15 * U, LANE + 3 * U))
    shaded_blob(img, base, tuple(min(255, c + 90) for c in col), tuple(c // 3 for c in col), lx=0.3, ly=0.2)
    draw_icon_icon = {'ball': 'ball', 'ghost': 'ghost', 'car': 'car'}[icon]
    draw_icon(draw_icon_icon, cx, LANE - 16 * U, U)

stand_token('ball', 2 * 64 * S + 18 * S, (220, 60, 50), S * 1.0)
stand_token('ghost', 2 * 64 * S + 44 * S, (60, 110, 230), S * 1.0)
stand_token('car', 4 * 64 * S + 32 * S, (60, 180, 80), S * 1.0)

# -------- dice resting on the table (top right)
for (dx, dy, v, rot) in ((196 * S, 62 * S, 5, -8), (222 * S, 68 * S, 3, 10)):
    dsz = 20 * S
    die = Image.new('RGBA', (dsz + 8 * S, dsz + 8 * S), (0, 0, 0, 0))
    dm = Image.new('L', die.size, 0)
    ImageDraw.Draw(dm).rounded_rectangle((4 * S, 4 * S, 4 * S + dsz, 4 * S + dsz), 4 * S, fill=255)
    face = Image.new('RGB', die.size, (250, 245, 230))
    shaded_blob(face, dm, (255, 255, 250), (190, 180, 160), lx=0.25, ly=0.2, spec=False)
    fd = ImageDraw.Draw(face)
    pips = {1: [(0, 0)], 3: [(-1, -1), (0, 0), (1, 1)], 5: [(-1, -1), (1, -1), (0, 0), (-1, 1), (1, 1)]}[v]
    c0 = 4 * S + dsz // 2
    for px, py in pips:
        x, y = c0 + px * 6 * S, c0 + py * 6 * S
        fd.ellipse((x - 2 * S, y - 2 * S, x + 2 * S, y + 2 * S), fill=(30, 20, 20) if v != 1 else (200, 20, 20))
    die.paste(face, (0, 0), dm)
    die.putalpha(dm)
    die = die.rotate(rot, Image.BICUBIC, expand=True)
    a = die.split()[3]
    sh = Image.new('L', img.size, 0)
    sh.paste(a, (dx + 3 * S, dy + 5 * S), a)
    img.paste((25, 12, 5), (0, 0), sh.filter(ImageFilter.GaussianBlur(3 * S)).point(lambda q: q * 2 // 3))
    img.paste(die, (dx, dy), die)

# -------- parchment turn card (top left)
pbox = (6 * S, 6 * S, 150 * S, 44 * S)
pm = rrect_mask(img.size, pbox, 4 * S)
shadow(img, pm, (4 * S, 5 * S), 5 * S, 170)
img.paste(paper(pbox[2] - pbox[0], pbox[3] - pbox[1], (240, 225, 190)), pbox[:2], pm.crop(pbox))
dpar = ImageDraw.Draw(img)
dpar.rounded_rectangle(pbox, 4 * S, outline=(150, 100, 40), width=S)
# roll button: red lacquer
bbox = (12 * S, 27 * S, 60 * S, 40 * S)
bm = rrect_mask(img.size, bbox, 3 * S)
shaded_blob(img, bm, (255, 110, 90), (140, 20, 20), lx=0.3, ly=0.15)
bbox2 = (66 * S, 27 * S, 118 * S, 40 * S)
bm2 = rrect_mask(img.size, bbox2, 3 * S)
shaded_blob(img, bm2, (250, 235, 200), (170, 140, 90), lx=0.3, ly=0.15, spec=False)

# -------- ticker: a brass plate
tk = vgrad(W, 10 * S, (230, 190, 90), (120, 80, 20))
img.paste(tk, (0, 186 * S))
ImageDraw.Draw(img).line((0, 186 * S, W, 186 * S), fill=(255, 240, 180), width=S)

# -------- HUD: four wooden plaques
hud = wood(W, 60 * S, (95, 55, 28), (50, 28, 12))
img.paste(hud, (0, 196 * S))
PL = [((220, 60, 50), 'hat'), ((60, 110, 230), 'dog'), ((60, 180, 80), 'ship'), ((230, 190, 40), None)]
for p, (col, tok) in enumerate(PL):
    x0 = p * 80 * S
    box = (x0 + 2 * S, 198 * S, x0 + 78 * S, 254 * S)
    m = rrect_mask(img.size, box, 4 * S)
    shadow(img, m, (2 * S, 3 * S), 3 * S, 160)
    inner = wood(box[2] - box[0], box[3] - box[1], (150, 95, 50), (100, 60, 28))
    img.paste(inner, box[:2], m.crop(box))
    ImageDraw.Draw(img).rounded_rectangle(box, 4 * S, outline=(255, 215, 110) if p == 0 else (180, 130, 60), width=2 * S if p == 0 else S)
    # portrait medallion
    mc = (x0 + 18 * S, 216 * S)
    mm = ellipse_mask(img.size, (mc[0] - 14 * S, mc[1] - 14 * S, mc[0] + 14 * S, mc[1] + 14 * S))
    shaded_blob(img, mm, (255, 230, 140), (130, 90, 20))
    mm2 = ellipse_mask(img.size, (mc[0] - 11 * S, mc[1] - 11 * S, mc[0] + 11 * S, mc[1] + 11 * S))
    shaded_blob(img, mm2, tuple(min(255, c + 70) for c in col), tuple(c // 3 for c in col), spec=False)
    if tok:
        fn = {'hat': token_hat, 'dog': token_dog, 'ship': token_ship}[tok]
        big = fn(0, 0)
        # draw a small version: render separately
        t = Image.new('L', (40 * S, 40 * S), 0)
        tm = fn(20 * S, 34 * S).crop((0, 0, 40 * S, 40 * S)) if False else None
    # ownership: little cards
    for k in range(7):
        cx0 = x0 + 6 * S + k * 10 * S
        cb = (cx0, 240 * S, cx0 + 8 * S, 251 * S)
        cm = rrect_mask(img.size, cb, S)
        own = (p == 0 and k in (0, 3)) or (p == 1 and k in (2,)) or (p == 2 and k in (5, 6))
        cols = [(120, 72, 40), (110, 190, 235), (230, 90, 160), (240, 140, 40), (220, 50, 40), (240, 210, 40), (40, 160, 70)]
        if own:
            img.paste(paper(8 * S, 11 * S), cb[:2], cm.crop(cb))
            ImageDraw.Draw(img).rectangle((cb[0] + S, cb[1] + S, cb[2] - S, cb[1] + 4 * S), fill=cols[k])
        else:
            img.paste((70, 42, 20), (0, 0), cm.point(lambda v: v // 2))

# small tokens in the medallions
for p, icon in enumerate(['ball', 'ghost', 'car', None]):
    if icon:
        draw_icon(icon, p * 80 * S + 18 * S, 217 * S, S * 0.72)

# ------------------------------------------------------------------ to Amiga colours
small = img.resize((320, 256), Image.LANCZOS)
FIXED = [(38, 60, 48), (22, 34, 28), (0, 0, 0), (255, 255, 255), (40, 25, 15), (255, 220, 110), (220, 60, 50), (60, 110, 230), (60, 180, 80),
         (230, 190, 40), (230, 90, 160), (110, 190, 235), (120, 72, 40), (200, 30, 30), (245, 236, 210)]
rest = small.quantize(colors=32 - len(FIXED), method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE).getpalette()[:3 * (32 - len(FIXED))]
pal = [v for c in FIXED for v in c] + rest
pal = [(v & 0xf0) | (v >> 4) for v in pal]
pimg = Image.new('P', (1, 1)); pimg.putpalette(pal + [0] * (768 - len(pal)))
q = small.quantize(palette=pimg, dither=Image.Dither.NONE)
out = q.convert('RGB')

# ------------------------------------------------------------------ crisp pixel text
def nearest(rgb):
    best, bi = 1e9, 0
    for i in range(32):
        r, g, b = pal[i * 3:i * 3 + 3]
        d = (r - rgb[0]) ** 2 + (g - rgb[1]) ** 2 + (b - rgb[2]) ** 2
        if d < best:
            best, bi = d, i
    return tuple(pal[bi * 3:bi * 3 + 3])

d = ImageDraw.Draw(out)
d.fontmode = '1'
fname = ImageFont.truetype(SANS_C, 8)
fsmall = ImageFont.truetype(SANS_C, 7)
fbig = ImageFont.truetype(SERIF, 9)

def text(x, y, s, f, col, sh=None, center=False):
    if center:
        w = d.textlength(s, font=f)
        x = x - w / 2
    if sh:
        d.text((x + 1, y + 1), s, font=f, fill=nearest(sh))
    d.text((x, y), s, font=f, fill=nearest(col))

for i, (kind, band, l1, l2, price, icon) in enumerate(TILES):
    cx = i * 64 + 3 + 29
    text(cx, 114 if band else 106, l1, fname, (40, 25, 15), center=True)
    text(cx, 122 if band else 114, l2, fname, (40, 25, 15), center=True)
    if price:
        text(cx, 164, price + ' coins', fsmall, (110, 60, 20), center=True)

text(12, 10, "Mark's turn", fbig, (90, 40, 10))
text(36, 29, 'Roll', fname, (255, 245, 220), (90, 10, 10), center=True)
text(92, 29, 'Trade', fname, (70, 40, 15), center=True)
text(4, 187, 'Mark rolls 5 + 3 and lands on RC Pit Lane', fname, (60, 30, 5))
text(316 - d.textlength('Round 3', font=fname), 187, 'Round 3', fname, (60, 30, 5))
NAMES = [('Mark', '1360', 'Human'), ('Spook Sam', '1500', 'CPU'), ('Capt. Bo', '1215', 'CPU'), ('Free seat', '', '')]
for p, (nm, coins, typ) in enumerate(NAMES):
    x0 = p * 80
    text(x0 + 35, 203, nm, fname, (255, 240, 200), (40, 20, 5))
    if coins:
        text(x0 + 35, 214, coins, fbig, (255, 220, 110), (40, 20, 5))
        text(x0 + 35, 227, typ, fsmall, (230, 200, 160), (40, 20, 5))

out.save(OUT)
out.resize((960, 768), Image.NEAREST).save(OUT.replace('.png', '_x3.png'))
img.resize((960, 768), Image.LANCZOS).save(OUT.replace('.png', '_hires.png'))
print('ok', len(set(out.getdata())))
