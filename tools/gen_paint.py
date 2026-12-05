#!/usr/bin/env python3
"""gen_paint.py - the painted look of Stronkie's Opoly (V0.4).
Everything is painted at 4x with soft light, shadows, wood, paper and metal, then scaled
to Amiga size and reduced to ONE 32-colour palette for the game screen.

Writes src/paintgfx.c / src/paintgfx.h / src/palette.h:
  game_pal32      the 32 colours (12 bit)
  bg_img          320x186 the room and the table behind the view
  strip_img       the street tiles as one long strip (40 tiles + 6 repeated), 80 high
  pic_img[40]     64x48 pictures for the property cards
  over_img        320x184 the tilted board on the table
  over_pos[40]    the centre of every square on the tilted board
  hud_img         320x70  the brass news strip + the four wooden player plaques
  parch_img       320x178 the parchment popup (drawn at x 8..311)
  tok_img[10]     painted tokens: mask + 5 planes, 6 bytes x 28 rows each
  logo_img        160x24 the Stronkie's Opoly sign
Usage: gen_paint.py banner.png srcdir"""
import sys, os, math, re
import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont, ImageChops

BANNER, OUTDIR = sys.argv[1], sys.argv[2]
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
S = 4
rng = np.random.default_rng(7)
SANS_C = '/usr/share/fonts/truetype/dejavu/DejaVuSansCondensed-Bold.ttf'
SERIF = '/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf'
ban = Image.open(BANNER).convert('RGB')

# ------------------------------------------------------------------ painting helpers
def noise(w, h, blur=1.5, amp=1.0):
    n = Image.fromarray((rng.random((h, w)) * 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(blur))
    return (np.asarray(n).astype(float) / 255.0 - 0.5) * amp

def wood(w, h, base=(120, 70, 35), dark=(70, 38, 18)):
    y = np.arange(h)[:, None].astype(float)
    x = np.arange(w)[None, :].astype(float)
    n = noise(w, h, 6, 1) * 30
    t = ((np.sin((y + n + np.sin(x / 90.0) * 12) / 7.0) + 1) / 2) ** 3
    fine = noise(w, h, 0.8, 1) * 0.25
    c = np.array(base)[None, None, :] * (1 - t[..., None] * 0.45) + np.array(dark)[None, None, :] * (t[..., None] * 0.45)
    c = c * (1 + fine[..., None] * 0.6)
    return Image.fromarray(np.clip(c, 0, 255).astype(np.uint8))

def paper(w, h, base=(244, 234, 208), vign=0.12):
    n = noise(w, h, 1.0, 1) * 18 + noise(w, h, 8, 1) * 14
    c = np.array(base)[None, None, :] + n[..., None]
    yy, xx = np.mgrid[0:h, 0:w]
    v = 1 - vign * (((xx - w / 2) / (w / 2)) ** 2 + ((yy - h / 2) / (h / 2)) ** 2)
    return Image.fromarray(np.clip(c * v[..., None], 0, 255).astype(np.uint8))

def vgrad(w, h, top, bot):
    t = np.linspace(0, 1, max(h, 1))[:, None, None]
    c = np.array(top)[None, None, :] * (1 - t) + np.array(bot)[None, None, :] * t
    return Image.fromarray(np.repeat(c, w, 1).astype(np.uint8))

def shadow(img, mask, off=(6, 8), blur=8, alpha=150):
    sh = Image.new('L', img.size, 0)
    sh.paste(mask, (int(off[0]), int(off[1])), mask)
    sh = sh.filter(ImageFilter.GaussianBlur(blur)).point(lambda v: v * alpha // 255)
    img.paste((20, 10, 5), (0, 0), sh)

def rrect_mask(size, box, r):
    m = Image.new('L', size, 0)
    ImageDraw.Draw(m).rounded_rectangle(box, r, fill=255)
    return m

def ellipse_mask(size, box):
    m = Image.new('L', size, 0)
    ImageDraw.Draw(m).ellipse(box, fill=255)
    return m

def shaded_blob(img, mask, light, dark, lx=0.3, ly=0.25, spec=True):
    bb = mask.getbbox()
    if not bb:
        return
    x0, y0, x1, y1 = bb
    w, h = x1 - x0, y1 - y0
    yy, xx = np.mgrid[0:h, 0:w]
    cx, cy = w * lx, h * ly
    t = np.clip(np.sqrt(((xx - cx) / w) ** 2 + ((yy - cy) / h) ** 2), 0, 1)
    c = np.array(light)[None, None, :] * (1 - t[..., None]) + np.array(dark)[None, None, :] * t[..., None]
    if spec:
        s = np.exp(-(((xx - cx) / (w * 0.12 + 1)) ** 2 + ((yy - cy) / (h * 0.10 + 1)) ** 2))
        c = c + s[..., None] * 110
    img.paste(Image.fromarray(np.clip(c, 0, 255).astype(np.uint8)), (x0, y0), mask.crop(bb))

def lighter(c, k=1.35, a=30): return tuple(min(255, int(v * k + a)) for v in c)
def darker(c, k=0.55): return tuple(int(v * k) for v in c)

# ------------------------------------------------------------------ the painted icons
def W_(v): return max(1, int(v))

def icon_mask(img):
    return Image.new('L', img.size, 0)

def draw_icon(img, icon, cx, cy, U):
    d = ImageDraw.Draw(img)
    def blob(shape_fn, light, dark, sh=True, spec=True, lx=0.3, ly=0.25):
        m = icon_mask(img)
        shape_fn(ImageDraw.Draw(m))
        if sh:
            shadow(img, m, (2.5 * U, 3.5 * U), 2.5 * U, 120)
        shaded_blob(img, m, light, dark, lx, ly, spec)
        return m
    if icon == 'ball':
        blob(lambda m: m.ellipse((cx - 11 * U, cy - 11 * U, cx + 11 * U, cy + 11 * U), fill=255), (255, 255, 250), (165, 155, 145))
        d.arc((cx - 20 * U, cy - 11 * U, cx - 3 * U, cy + 11 * U), -50, 50, fill=(200, 30, 30), width=W_(U))
        d.arc((cx + 3 * U, cy - 11 * U, cx + 20 * U, cy + 11 * U), 130, 230, fill=(200, 30, 30), width=W_(U))
    elif icon == 'chest':
        m = icon_mask(img); ImageDraw.Draw(m).rounded_rectangle((cx - 14 * U, cy - 6 * U, cx + 14 * U, cy + 10 * U), 2 * U, fill=255)
        shadow(img, m, (3 * U, 4 * U), 3 * U, 130)
        bx0, by0 = int(cx - 14 * U), int(cy - 6 * U)
        w2 = wood(W_(28 * U), W_(16 * U), (150, 90, 40), (90, 50, 20))
        img.paste(w2, (bx0, by0), m.crop((bx0, by0, bx0 + w2.width, by0 + w2.height)))
        blob(lambda m: m.chord((cx - 14 * U, cy - 16 * U, cx + 14 * U, cy + 4 * U), 180, 360, fill=255), (190, 120, 60), (90, 50, 20), sh=False, spec=False)
        for bx in (cx - 9 * U, cx + 7 * U):
            blob(lambda m, bx=bx: m.rectangle((bx, cy - 12 * U, bx + 2 * U, cy + 10 * U), fill=255), (255, 230, 120), (150, 100, 20), sh=False)
        blob(lambda m: m.rounded_rectangle((cx - 3 * U, cy - 4 * U, cx + 3 * U, cy + 3 * U), U, fill=255), (255, 235, 140), (160, 110, 20), sh=False)
    elif icon == 'car':
        def body(m):
            m.rounded_rectangle((cx - 16 * U, cy - 2 * U, cx + 16 * U, cy + 7 * U), 3 * U, fill=255)
            m.polygon([(cx - 8 * U, cy - 2 * U), (cx - 4 * U, cy - 9 * U), (cx + 6 * U, cy - 9 * U), (cx + 10 * U, cy - 2 * U)], fill=255)
        blob(body, (255, 120, 100), (130, 10, 10))
        blob(lambda m: m.polygon([(cx - 6 * U, cy - 3 * U), (cx - 3 * U, cy - 8 * U), (cx + 5 * U, cy - 8 * U), (cx + 8 * U, cy - 3 * U)], fill=255), (220, 240, 255), (60, 90, 130), sh=False)
        for wx in (cx - 9 * U, cx + 9 * U):
            blob(lambda m, wx=wx: m.ellipse((wx - 4 * U, cy + 3 * U, wx + 4 * U, cy + 11 * U), fill=255), (130, 130, 130), (10, 10, 10), sh=False)
    elif icon == 'mug':
        blob(lambda m: m.rounded_rectangle((cx - 9 * U, cy - 9 * U, cx + 7 * U, cy + 11 * U), 2 * U, fill=255), (255, 220, 110), (170, 100, 10), lx=0.25)
        d.arc((cx + 3 * U, cy - 5 * U, cx + 15 * U, cy + 7 * U), -90, 90, fill=(200, 140, 40), width=W_(2 * U))
        blob(lambda m: m.ellipse((cx - 11 * U, cy - 14 * U, cx + 9 * U, cy - 5 * U), fill=255), (255, 255, 255), (200, 200, 190), sh=False)
    elif icon == 'ghost':
        def g(m):
            m.ellipse((cx - 11 * U, cy - 15 * U, cx + 11 * U, cy + 5 * U), fill=255)
            m.rectangle((cx - 11 * U, cy - 5 * U, cx + 11 * U, cy + 10 * U), fill=255)
            for k in range(4):
                m.ellipse((cx - 11 * U + k * 6 * U - U, cy + 7 * U, cx - 11 * U + k * 6 * U + 5 * U, cy + 13 * U), fill=255)
        blob(g, (255, 255, 255), (150, 160, 200))
        for ex in (cx - 6 * U, cx + 2 * U):
            d.ellipse((ex, cy - 7 * U, ex + 4 * U, cy - 2 * U), fill=(20, 20, 40))
        d.ellipse((cx - 3 * U, cy, cx + 3 * U, cy + 4 * U), fill=(40, 20, 40))
    elif icon == 'coin':
        blob(lambda m: m.ellipse((cx - 12 * U, cy - 12 * U, cx + 12 * U, cy + 12 * U), fill=255), (255, 235, 130), (160, 105, 15))
        d.ellipse((cx - 8 * U, cy - 8 * U, cx + 8 * U, cy + 8 * U), outline=(170, 115, 20), width=W_(U))
        f = ImageFont.truetype(SERIF, W_(13 * U))
        d.text((cx, cy), 'S', font=f, fill=(150, 95, 10), anchor='mm')
    elif icon == 'train':
        blob(lambda m: m.rounded_rectangle((cx - 15 * U, cy - 8 * U, cx + 13 * U, cy + 6 * U), 2 * U, fill=255), (90, 90, 110), (20, 20, 30))
        blob(lambda m: m.rectangle((cx + 4 * U, cy - 15 * U, cx + 12 * U, cy - 6 * U), fill=255), (90, 90, 110), (20, 20, 30), sh=False)
        blob(lambda m: m.rectangle((cx - 13 * U, cy - 13 * U, cx - 8 * U, cy - 7 * U), fill=255), (60, 60, 70), (10, 10, 10), sh=False)
        blob(lambda m: m.rectangle((cx - 16 * U, cy - 1 * U, cx + 14 * U, cy + 2 * U), fill=255), (230, 70, 50), (120, 20, 10), sh=False)
        for wx in (cx - 10 * U, cx - 2 * U, cx + 7 * U):
            blob(lambda m, wx=wx: m.ellipse((wx - 4 * U, cy + 3 * U, wx + 4 * U, cy + 11 * U), fill=255), (140, 140, 140), (10, 10, 10), sh=False)
        d.ellipse((cx - 14 * U, cy - 22 * U, cx - 6 * U, cy - 15 * U), fill=(235, 235, 235))
    elif icon == 'trophy':
        def cup(m):
            m.chord((cx - 12 * U, cy - 20 * U, cx + 12 * U, cy + 4 * U), 0, 180, fill=255)
            m.rectangle((cx - 12 * U, cy - 13 * U, cx + 12 * U, cy - 8 * U), fill=255)
            m.rectangle((cx - 2 * U, cy + 2 * U, cx + 2 * U, cy + 8 * U), fill=255)
            m.rounded_rectangle((cx - 9 * U, cy + 7 * U, cx + 9 * U, cy + 12 * U), U, fill=255)
        blob(cup, (255, 240, 150), (160, 100, 10))
        d.arc((cx - 18 * U, cy - 13 * U, cx - 6 * U, cy - 1 * U), 90, 270, fill=(220, 160, 30), width=W_(2 * U))
        d.arc((cx + 6 * U, cy - 13 * U, cx + 18 * U, cy - 1 * U), -90, 90, fill=(220, 160, 30), width=W_(2 * U))
    elif icon == 'tile':
        for k, (ox, oy, col) in enumerate(((-11, -4, (220, 60, 50)), (0, -8, (60, 110, 230)), (11, -2, (240, 190, 40)))):
            blob(lambda m, ox=ox, oy=oy: m.rounded_rectangle((cx + (ox - 6) * U, cy + (oy - 8) * U, cx + (ox + 6) * U, cy + (oy + 10) * U), 2 * U, fill=255), (255, 250, 235), (190, 180, 160), spec=False)
            f = ImageFont.truetype(SANS_C, W_(10 * U))
            d.text((cx + ox * U, cy + (oy + 1) * U), str(k + 3), font=f, fill=col, anchor='mm')
    elif icon == 'bolt':
        blob(lambda m: m.polygon([(cx + 2 * U, cy - 16 * U), (cx - 10 * U, cy + 2 * U), (cx - 1 * U, cy + 2 * U), (cx - 4 * U, cy + 16 * U), (cx + 10 * U, cy - 3 * U), (cx + 1 * U, cy - 3 * U)], fill=255), (255, 250, 150), (210, 140, 10))
    elif icon == 'haunt':
        blob(lambda m: m.rectangle((cx - 12 * U, cy - 6 * U, cx + 12 * U, cy + 12 * U), fill=255), (120, 90, 130), (40, 25, 50))
        blob(lambda m: m.polygon([(cx - 15 * U, cy - 5 * U), (cx, cy - 18 * U), (cx + 15 * U, cy - 5 * U)], fill=255), (90, 60, 100), (30, 15, 35), sh=False)
        for wx, wy in ((cx - 8 * U, cy - 2 * U), (cx + 3 * U, cy - 2 * U)):
            d.rectangle((wx, wy, wx + 5 * U, wy + 5 * U), fill=(255, 220, 90))
        d.rectangle((cx - 3 * U, cy + 4 * U, cx + 3 * U, cy + 12 * U), fill=(40, 20, 15))
    elif icon == 'pinball':
        blob(lambda m: m.ellipse((cx - 12 * U, cy - 12 * U, cx + 12 * U, cy + 12 * U), fill=255), (255, 255, 255), (60, 70, 90), lx=0.32, ly=0.28)
        d.ellipse((cx - 6 * U, cy - 8 * U, cx - 1 * U, cy - 4 * U), fill=(255, 255, 255))
    elif icon == 'rocket':
        blob(lambda m: m.ellipse((cx - 7 * U, cy - 17 * U, cx + 7 * U, cy + 9 * U), fill=255), (250, 250, 255), (130, 140, 170))
        blob(lambda m: m.polygon([(cx - 7 * U, cy + 2 * U), (cx - 13 * U, cy + 12 * U), (cx - 5 * U, cy + 9 * U)], fill=255), (240, 80, 60), (120, 20, 10), sh=False)
        blob(lambda m: m.polygon([(cx + 7 * U, cy + 2 * U), (cx + 13 * U, cy + 12 * U), (cx + 5 * U, cy + 9 * U)], fill=255), (240, 80, 60), (120, 20, 10), sh=False)
        d.ellipse((cx - 3 * U, cy - 8 * U, cx + 3 * U, cy - 2 * U), fill=(70, 140, 220), outline=(40, 40, 60), width=W_(U * 0.6))
        blob(lambda m: m.polygon([(cx - 4 * U, cy + 9 * U), (cx, cy + 17 * U), (cx + 4 * U, cy + 9 * U)], fill=255), (255, 240, 120), (240, 100, 20), sh=False, spec=False)
    elif icon == 'snake':
        pts = [(cx - 14 * U + i * U, cy + 6 * U + math.sin(i / 4.0) * 6 * U) for i in range(26)]
        m = icon_mask(img); dm = ImageDraw.Draw(m)
        for (x, y) in pts:
            dm.ellipse((x - 3 * U, y - 3 * U, x + 3 * U, y + 3 * U), fill=255)
        dm.ellipse((cx + 8 * U, cy - 6 * U, cx + 18 * U, cy + 4 * U), fill=255)
        shadow(img, m, (2 * U, 3 * U), 2 * U, 110)
        shaded_blob(img, m, (150, 230, 120), (20, 100, 30), 0.4, 0.2)
        d.ellipse((cx + 13 * U, cy - 3 * U, cx + 15 * U, cy - 1 * U), fill=(10, 10, 10))
        d.line((cx + 18 * U, cy, cx + 22 * U, cy + 2 * U), fill=(220, 40, 40), width=W_(U * 0.7))
    elif icon == 'pipe':
        blob(lambda m: m.rectangle((cx - 15 * U, cy - 4 * U, cx + 2 * U, cy + 4 * U), fill=255), (200, 210, 220), (70, 80, 90), lx=0.5, ly=0.2)
        blob(lambda m: m.rectangle((cx - 4 * U, cy - 15 * U, cx + 4 * U, cy + 2 * U), fill=255), (200, 210, 220), (70, 80, 90), lx=0.3, ly=0.5, sh=False)
        blob(lambda m: m.ellipse((cx - 6 * U, cy - 6 * U, cx + 6 * U, cy + 6 * U), fill=255), (220, 230, 240), (80, 90, 100), sh=False)
        d.ellipse((cx + 4 * U, cy + 6 * U, cx + 10 * U, cy + 14 * U), fill=(80, 160, 240))
    elif icon == 'robot':
        blob(lambda m: m.rounded_rectangle((cx - 10 * U, cy - 14 * U, cx + 10 * U, cy + 1 * U), 3 * U, fill=255), (220, 225, 235), (90, 95, 110))
        blob(lambda m: m.rounded_rectangle((cx - 8 * U, cy + 2 * U, cx + 8 * U, cy + 13 * U), 2 * U, fill=255), (200, 205, 215), (80, 85, 100), sh=False)
        for ex in (cx - 6 * U, cx + 2 * U):
            d.ellipse((ex, cy - 9 * U, ex + 4 * U, cy - 5 * U), fill=(60, 220, 255))
        d.line((cx, cy - 14 * U, cx, cy - 19 * U), fill=(90, 90, 100), width=W_(U))
        d.ellipse((cx - 2 * U, cy - 22 * U, cx + 2 * U, cy - 18 * U), fill=(230, 50, 40))
    elif icon in ('ship', 'ferry'):
        hull = (230, 70, 50) if icon == 'ferry' else (110, 120, 135)
        blob(lambda m: m.polygon([(cx - 17 * U, cy), (cx + 17 * U, cy), (cx + 11 * U, cy + 9 * U), (cx - 11 * U, cy + 9 * U)], fill=255), lighter(hull, 1.2, 20), darker(hull))
        blob(lambda m: m.rectangle((cx - 9 * U, cy - 8 * U, cx + 6 * U, cy), fill=255), (245, 245, 250), (150, 155, 170), sh=False)
        blob(lambda m: m.rectangle((cx - 2 * U, cy - 16 * U, cx + 3 * U, cy - 8 * U), fill=255), (60, 60, 70), (10, 10, 10), sh=False)
        d.rectangle((cx - 20 * U, cy + 9 * U, cx + 20 * U, cy + 12 * U), fill=(70, 130, 210))
    elif icon == 'slot':
        blob(lambda m: m.rounded_rectangle((cx - 13 * U, cy - 14 * U, cx + 11 * U, cy + 12 * U), 3 * U, fill=255), (240, 80, 60), (120, 15, 10))
        d.rectangle((cx - 9 * U, cy - 7 * U, cx + 7 * U, cy + 1 * U), fill=(255, 250, 235))
        for k, col in enumerate(((220, 30, 30), (240, 190, 20), (220, 30, 30))):
            d.ellipse((cx - 8 * U + k * 5 * U, cy - 6 * U, cx - 4 * U + k * 5 * U, cy - 2 * U), fill=col)
        d.line((cx + 13 * U, cy - 6 * U, cx + 13 * U, cy - 16 * U), fill=(160, 160, 170), width=W_(U * 1.4))
        d.ellipse((cx + 10 * U, cy - 20 * U, cx + 16 * U, cy - 14 * U), fill=(230, 40, 40))
    elif icon == 'tower':
        blob(lambda m: m.polygon([(cx - 6 * U, cy + 13 * U), (cx - 3 * U, cy - 12 * U), (cx + 3 * U, cy - 12 * U), (cx + 6 * U, cy + 13 * U)], fill=255), (130, 110, 150), (35, 25, 50))
        blob(lambda m: m.polygon([(cx - 4 * U, cy - 12 * U), (cx, cy - 21 * U), (cx + 4 * U, cy - 12 * U)], fill=255), (110, 80, 120), (30, 15, 35), sh=False)
        for k in range(4):
            d.rectangle((cx - 1 * U, cy - 8 * U + k * 5 * U, cx + 1 * U, cy - 6 * U + k * 5 * U), fill=(255, 220, 90))
    elif icon == 'planet':
        blob(lambda m: m.ellipse((cx - 10 * U, cy - 10 * U, cx + 10 * U, cy + 10 * U), fill=255), (255, 190, 120), (150, 60, 30))
        d.arc((cx - 18 * U, cy - 5 * U, cx + 18 * U, cy + 6 * U), 10, 170, fill=(240, 220, 160), width=W_(2 * U))
    elif icon == 'pc':
        blob(lambda m: m.rounded_rectangle((cx - 14 * U, cy - 13 * U, cx + 14 * U, cy + 6 * U), 2 * U, fill=255), (240, 235, 215), (150, 140, 120))
        d.rectangle((cx - 10 * U, cy - 9 * U, cx + 10 * U, cy + 2 * U), fill=(40, 90, 200))
        d.rectangle((cx - 8 * U, cy - 7 * U, cx - 2 * U, cy - 5 * U), fill=(255, 255, 255))
        blob(lambda m: m.rounded_rectangle((cx - 16 * U, cy + 8 * U, cx + 16 * U, cy + 13 * U), U, fill=255), (240, 235, 215), (150, 140, 120), sh=False)
    elif icon == 'drop':
        blob(lambda m: (m.ellipse((cx - 10 * U, cy - 4 * U, cx + 10 * U, cy + 14 * U), fill=255), m.polygon([(cx - 9 * U, cy + 2 * U), (cx, cy - 16 * U), (cx + 9 * U, cy + 2 * U)], fill=255)), (170, 220, 255), (30, 90, 190), lx=0.35, ly=0.45)
    elif icon == 'clock':
        blob(lambda m: m.ellipse((cx - 12 * U, cy - 12 * U, cx + 12 * U, cy + 12 * U), fill=255), (255, 230, 130), (160, 100, 10))
        d.ellipse((cx - 9 * U, cy - 9 * U, cx + 9 * U, cy + 9 * U), fill=(255, 250, 235))
        d.line((cx, cy, cx, cy - 7 * U), fill=(30, 20, 20), width=W_(U * 1.3))
        d.line((cx, cy, cx + 5 * U, cy + 2 * U), fill=(30, 20, 20), width=W_(U * 1.3))
    elif icon == 'castle':
        def cs(m):
            m.rectangle((cx - 13 * U, cy - 6 * U, cx + 13 * U, cy + 12 * U), fill=255)
            for k in range(5):
                m.rectangle((cx - 13 * U + k * 6 * U, cy - 10 * U, cx - 10 * U + k * 6 * U, cy - 6 * U), fill=255)
            m.rectangle((cx - 4 * U, cy - 18 * U, cx + 4 * U, cy - 6 * U), fill=255)
        blob(cs, (215, 205, 190), (100, 90, 80), spec=False)
        d.rounded_rectangle((cx - 3 * U, cy + 4 * U, cx + 3 * U, cy + 12 * U), 2 * U, fill=(60, 35, 20))
        d.polygon([(cx, cy - 26 * U), (cx, cy - 18 * U), (cx + 7 * U, cy - 22 * U)], fill=(220, 50, 40))
    elif icon == 'star':
        pts = []
        for k in range(10):
            r = (14 if k % 2 == 0 else 6) * U
            a = -math.pi / 2 + k * math.pi / 5
            pts.append((cx + r * math.cos(a), cy + r * math.sin(a)))
        blob(lambda m: m.polygon(pts, fill=255), (255, 245, 160), (200, 130, 10))
    elif icon == 'crown':
        blob(lambda m: m.polygon([(cx - 14 * U, cy + 8 * U), (cx - 14 * U, cy - 8 * U), (cx - 7 * U, cy), (cx, cy - 12 * U), (cx + 7 * U, cy), (cx + 14 * U, cy - 8 * U), (cx + 14 * U, cy + 8 * U)], fill=255), (255, 240, 140), (170, 110, 10))
        for k, col in enumerate(((220, 40, 40), (60, 110, 230), (40, 170, 80))):
            d.ellipse((cx - 9 * U + k * 8 * U, cy + 1 * U, cx - 5 * U + k * 8 * U, cy + 5 * U), fill=col)
    elif icon == 'mascot':
        # the real Fluffy Stronkie from the banner, in a gold frame
        face = ban.crop((150, 40, 380, 270)).resize((W_(26 * U), W_(26 * U)), Image.LANCZOS)
        m = ellipse_mask(img.size, (cx - 13 * U, cy - 13 * U, cx + 13 * U, cy + 13 * U))
        shadow(img, m, (2 * U, 3 * U), 2.5 * U, 130)
        img.paste(face, (int(cx - 13 * U), int(cy - 13 * U)), m.crop((int(cx - 13 * U), int(cy - 13 * U), int(cx - 13 * U) + face.width, int(cy - 13 * U) + face.height)))
        d.ellipse((cx - 13 * U, cy - 13 * U, cx + 13 * U, cy + 13 * U), outline=(230, 180, 60), width=W_(1.5 * U))
    elif icon == 'question':
        f = ImageFont.truetype(SERIF, W_(30 * U))
        m = icon_mask(img)
        ImageDraw.Draw(m).text((cx, cy), '?', font=f, fill=255, anchor='mm')
        shadow(img, m, (2 * U, 3 * U), 2 * U, 140)
        shaded_blob(img, m, (255, 220, 110), (200, 90, 10), 0.4, 0.2)
    elif icon == 'jail':
        draw_icon(img, 'ghost', cx, cy, U)
        for k in range(5):
            bx = cx - 14 * U + k * 7 * U
            blob(lambda m, bx=bx: m.rectangle((bx, cy - 17 * U, bx + 2 * U, cy + 15 * U), fill=255), (200, 205, 215), (60, 65, 80), sh=False, lx=0.2)
    elif icon == 'go':
        blob(lambda m: m.polygon([(cx - 16 * U, cy - 4 * U), (cx + 4 * U, cy - 4 * U), (cx + 4 * U, cy - 12 * U), (cx + 17 * U, cy), (cx + 4 * U, cy + 12 * U), (cx + 4 * U, cy + 4 * U), (cx - 16 * U, cy + 4 * U)], fill=255), (255, 110, 90), (150, 20, 15))
    elif icon == 'parking':
        draw_icon(img, 'car', cx, cy + 3 * U, U)
        f = ImageFont.truetype(SERIF, W_(12 * U))
        d.text((cx, cy - 13 * U), 'P', font=f, fill=(40, 90, 200), anchor='mm')
    elif icon == 'police':
        blob(lambda m: m.ellipse((cx - 12 * U, cy - 12 * U, cx + 12 * U, cy + 12 * U), fill=255), (90, 130, 230), (20, 40, 110))
        star = []
        for k in range(10):
            r = (9 if k % 2 == 0 else 4) * U
            a = -math.pi / 2 + k * math.pi / 5
            star.append((cx + r * math.cos(a), cy + r * math.sin(a)))
        blob(lambda m: m.polygon(star, fill=255), (255, 240, 150), (190, 130, 20), sh=False)
    elif icon == 'fluffy':
        blob(lambda m: m.ellipse((cx - 12 * U, cy - 13 * U, cx + 12 * U, cy + 11 * U), fill=255), (150, 200, 255), (30, 70, 170))
        for ex in (cx - 6 * U, cx + 2 * U):
            d.ellipse((ex, cy - 6 * U, ex + 5 * U, cy - 1 * U), fill=(255, 255, 255))
            d.ellipse((ex + 1.5 * U, cy - 4.5 * U, ex + 3.5 * U, cy - 2 * U), fill=(20, 20, 30))
        d.arc((cx - 4 * U, cy - 1 * U, cx + 4 * U, cy + 5 * U), 20, 160, fill=(30, 20, 40), width=W_(U))
        d.line((cx, cy - 13 * U, cx, cy - 18 * U), fill=(200, 160, 40), width=W_(U))
        d.ellipse((cx - 2 * U, cy - 21 * U, cx + 2 * U, cy - 17 * U), fill=(240, 200, 60))
    elif icon == 'dice':
        blob(lambda m: m.rounded_rectangle((cx - 10 * U, cy - 10 * U, cx + 10 * U, cy + 10 * U), 3 * U, fill=255), (255, 255, 250), (180, 170, 150), spec=False)
        for px, py in ((-1, -1), (1, -1), (0, 0), (-1, 1), (1, 1)):
            d.ellipse((cx + px * 5 * U - 2 * U, cy + py * 5 * U - 2 * U, cx + px * 5 * U + 2 * U, cy + py * 5 * U + 2 * U), fill=(30, 20, 20))
    elif icon == 'spaceship':
        blob(lambda m: m.ellipse((cx - 15 * U, cy - 4 * U, cx + 15 * U, cy + 6 * U), fill=255), (220, 225, 240), (80, 90, 120))
        blob(lambda m: m.ellipse((cx - 7 * U, cy - 11 * U, cx + 7 * U, cy + 1 * U), fill=255), (180, 230, 255), (40, 100, 170), sh=False)
        for k in range(3):
            d.ellipse((cx - 9 * U + k * 8 * U, cy + 1 * U, cx - 7 * U + k * 8 * U, cy + 3 * U), fill=(255, 220, 80))

# ------------------------------------------------------------------ the squares
src = open(os.path.join(ROOT, 'src', 'board.c')).read()
SQ = re.findall(r'\{(SQ_\w+), (G_\w+|\d+), (\d+), (?:R0|\{[^}]*\}), \d+, "([^"]*)", "([^"]*)", "([^"]*)", "([^"]*)"\}', src)
assert len(SQ) == 40, len(SQ)
GROUP_RGB = [(140, 85, 45), (120, 195, 235), (230, 95, 165), (240, 145, 45), (215, 55, 45), (240, 205, 50), (55, 165, 75), (45, 75, 170)]
ICON = {0: 'go', 1: 'ball', 2: 'chest', 3: 'car', 4: 'coin', 5: 'train', 6: 'trophy', 7: 'question', 8: 'tile', 9: 'mug',
        10: 'jail', 11: 'ghost', 12: 'bolt', 13: 'haunt', 14: 'pinball', 15: 'rocket', 16: 'snake', 17: 'chest', 18: 'pipe', 19: 'robot',
        20: 'parking', 21: 'ship', 22: 'question', 23: 'slot', 24: 'tower', 25: 'train', 26: 'planet', 27: 'pc', 28: 'drop', 29: 'clock',
        30: 'police', 31: 'castle', 32: 'trophy', 33: 'chest', 34: 'mascot', 35: 'ferry', 36: 'question', 37: 'star', 38: 'coin', 39: 'crown'}
NAMES = {0: ['Start', 'collect 200'], 1: ['Baseball', 'Dugout'], 2: ['Stronkie', 'Chest'], 3: ['RC Pit', 'Lane'], 4: ['Dev Tycoon', 'Tax'],
 5: ['RC Cup', 'Station'], 6: ['Summer', 'Stadium'], 7: ['Chance'], 8: ['Rummy', 'Tiles Cafe'], 9: ['Tabletop', 'Tavern'],
 10: ['Ghost Trap', 'Jail'], 11: ['Ghost Z.', 'Alley'], 12: ['GZ Power', 'Plant'], 13: ['Spook City', 'Haunted H.'],
 14: ['Pinball', 'Palace'], 15: ['Shuttle', 'Port'], 16: ['Snake', 'Garden'], 17: ['Stronkie', 'Chest'], 18: ['Pipe Panic', 'Alley'],
 19: ['Robot', 'Factory'], 20: ['Free', 'Parking'], 21: ['Battleship', 'Harbour'], 22: ['Chance'], 23: ['Slot Machine', 'Casino'],
 24: ['Spook City', 'Tower'], 25: ['Time Arcade', 'Express'], 26: ['Space Trader', 'Station'], 27: ['Dev Tycoon', 'Tower'],
 28: ['Water', 'Works'], 29: ['Time', 'Arcade'], 30: ['Busted!', 'go to jail'], 31: ['Stronkie', 'Castle'], 32: ['Summer Games', 'Arena'],
 33: ['Stronkie', 'Chest'], 34: ['Stronkie', 'Soft HQ'], 35: ['Battleship', 'Ferry'], 36: ['Chance'], 37: ['Universe', 'Plaza'],
 38: ['Jackpot', 'Tax'], 39: ["Champion's", 'Row']}

def band_of(sq):
    typ, grp = SQ[sq][0], SQ[sq][1]
    if typ == 'SQ_PROP':
        return GROUP_RGB[int(grp)]
    return {'SQ_STATION': (60, 60, 72), 'SQ_UTIL': (60, 60, 72), 'SQ_CHANCE': (70, 115, 230), 'SQ_CHEST': (240, 145, 45), 'SQ_TAX': (150, 35, 30)}.get(typ)

def price_of(sq):
    typ, price = SQ[sq][0], int(SQ[sq][2])
    if typ in ('SQ_PROP', 'SQ_STATION', 'SQ_UTIL'):
        return '%d coins' % price
    if typ == 'SQ_TAX':
        return 'pay %d' % price
    return ''

TW, TH = 64, 80
BOARD_RGB = (196, 222, 196)          # the game board under the cards (soft green)

def tile_hi(sq):
    """one tile at 4x: the board edge with a paper card on it"""
    w, h = TW * S, TH * S
    img = Image.new('RGB', (w, h))
    bd = paper(w, h, BOARD_RGB, 0.0)
    img.paste(bd, (0, 0))
    ImageDraw.Draw(img).rectangle((0, 0, w, 2 * S), fill=(60, 40, 25))
    ImageDraw.Draw(img).rectangle((0, h - 2 * S, w, h), fill=(60, 40, 25))
    box = (3 * S, 4 * S, w - 3 * S, h - 4 * S)
    m = rrect_mask(img.size, box, 4 * S)
    shadow(img, m, (2 * S, 3 * S), 3 * S, 150)
    img.paste(paper(box[2] - box[0], box[3] - box[1]), box[:2], m.crop(box))
    ImageDraw.Draw(img).rounded_rectangle(box, 4 * S, outline=(150, 120, 80), width=S // 2)
    band = band_of(sq)
    if band:
        bb = (box[0] + 2 * S, box[1] + 2 * S, box[2] - 2 * S, box[1] + 11 * S)
        bm = rrect_mask(img.size, bb, 2 * S)
        img.paste(vgrad(bb[2] - bb[0], bb[3] - bb[1], lighter(band), darker(band, 0.65)), bb[:2], bm.crop(bb))
    draw_icon(img, ICON[sq], w // 2, 49 * S, S * 0.95)
    return img

def picture_hi(sq):
    """64x48 card picture at 4x: a warm vignette and a big icon"""
    w, h = 64 * S, 48 * S
    img = paper(w, h, (236, 222, 190), 0.35)
    band = band_of(sq)
    if band:
        ImageDraw.Draw(img).rectangle((0, 0, w, 3 * S), fill=band)
    draw_icon(img, ICON[sq], w // 2, h // 2 + 3 * S, S * 1.25)
    ImageDraw.Draw(img).rectangle((0, 0, w - 1, h - 1), outline=(120, 85, 45), width=S // 2)
    return img

# ------------------------------------------------------------------ the room and the table
def background_hi():
    w, h = 320 * S, 186 * S
    img = Image.new('RGB', (w, h))
    wall = vgrad(w, 52 * S, (42, 64, 52), (24, 36, 30))
    wa = np.asarray(wall).astype(float)
    xx = np.arange(w)[None, :, None]
    wa = wa * (1 + noise(w, 52 * S, 3, 1)[..., None] * 0.08)
    img.paste(Image.fromarray(np.clip(wa, 0, 255).astype(np.uint8)), (0, 0))
    img.paste(vgrad(w, 4 * S, (150, 100, 50), (70, 40, 15)), (0, 44 * S))
    tab = wood(w, (186 - 50) * S, (138, 82, 40), (78, 42, 20))
    light = vgrad(w, tab.height, (255, 235, 200), (150, 110, 80))
    tab = ImageChops.multiply(tab, light)
    img.paste(tab, (0, 50 * S))
    img.paste(vgrad(w, 5 * S, (110, 62, 30), (40, 20, 10)), (0, 50 * S))
    # the board edge under the tiles casts a shadow on the table
    sh = Image.new('L', img.size, 0)
    ImageDraw.Draw(sh).rectangle((0, 98 * S, w, 178 * S), fill=255)
    img.paste((25, 12, 5), (0, 0), sh.filter(ImageFilter.GaussianBlur(4 * S)).point(lambda v: v * 2 // 3))
    return img

def hud_hi():
    w, h = 320 * S, 70 * S
    img = Image.new('RGB', (w, h))
    img.paste(vgrad(w, 10 * S, (232, 192, 95), (128, 86, 24)), (0, 0))
    ImageDraw.Draw(img).line((0, 0, w, 0), fill=(255, 240, 180), width=S)
    img.paste(wood(w, 60 * S, (95, 55, 28), (50, 28, 12)), (0, 10 * S))
    for p in range(4):
        x0 = p * 80 * S
        box = (x0 + 2 * S, 12 * S, x0 + 78 * S, 68 * S)
        m = rrect_mask(img.size, box, 4 * S)
        shadow(img, m, (2 * S, 3 * S), 3 * S, 160)
        img.paste(wood(box[2] - box[0], box[3] - box[1], (150, 95, 50), (100, 60, 28)), box[:2], m.crop(box))
        ImageDraw.Draw(img).rounded_rectangle(box, 4 * S, outline=(180, 130, 60), width=S)
        mc = (x0 + 19 * S, 30 * S)
        mm = ellipse_mask(img.size, (mc[0] - 16 * S, mc[1] - 16 * S, mc[0] + 16 * S, mc[1] + 16 * S))
        shaded_blob(img, mm, (255, 230, 140), (130, 90, 20))
        mm2 = ellipse_mask(img.size, (mc[0] - 13 * S, mc[1] - 13 * S, mc[0] + 13 * S, mc[1] + 13 * S))
        img.paste((70, 45, 25), (0, 0), mm2)
    return img

def parchment_hi():
    w, h = 320 * S, 178 * S
    img = Image.new('RGB', (w, h), (0, 0, 0))
    box = (8 * S, 0, 312 * S - 1, h - 1)
    img.paste(paper(box[2] - box[0], box[3] - box[1], (240, 226, 190), 0.18), box[:2])
    d = ImageDraw.Draw(img)
    d.rectangle(box, outline=(110, 70, 30), width=S)
    d.rectangle((box[0] + 2 * S, box[1] + 2 * S, box[2] - 2 * S, box[3] - 2 * S), outline=(190, 140, 60), width=S // 2)
    return img

# ------------------------------------------------------------------ the tilted board
def flat_board_hi():
    N = 1024
    img = paper(N, N, BOARD_RGB, 0.05)
    d = ImageDraw.Draw(img)
    C, L = 136, 94     # corner and cell size (1024 / (2*136 + 8*94) ...)
    L = (N - 2 * C) / 9.0
    def rect(sq):
        if sq == 0: return N - C, N - C, C, C
        if sq < 10: return N - C - L * sq, N - C, L, C
        if sq == 10: return 0, N - C, C, C
        if sq < 20: return 0, N - C - L * (sq - 10), C, L
        if sq == 20: return 0, 0, C, C
        if sq < 30: return C + L * (sq - 21), 0, L, C
        if sq == 30: return N - C, 0, C, C
        return N - C, C + L * (sq - 31), C, L
    for sq in range(40):
        x, y, w, h = rect(sq)
        d.rectangle((x, y, x + w, y + h), fill=(246, 238, 214), outline=(70, 50, 30), width=3)
        band = band_of(sq)
        if band and SQ[sq][0] == 'SQ_PROP':
            if sq < 10: d.rectangle((x + 2, y + 2, x + w - 2, y + 30), fill=band)
            elif sq < 20: d.rectangle((x + w - 30, y + 2, x + w - 2, y + h - 2), fill=band)
            elif sq < 30: d.rectangle((x + 2, y + h - 30, x + w - 2, y + h - 2), fill=band)
            else: d.rectangle((x + 2, y + 2, x + 30, y + h - 2), fill=band)
        cx, cy = x + w / 2, y + h / 2
        if sq < 10 and sq: cy += 12
        elif 10 < sq < 20: cx -= 12
        elif 20 < sq < 30: cy -= 12
        elif sq > 30: cx += 12
        draw_icon(img, ICON[sq], cx, cy, 1.8 if sq % 10 else 3.0)
    # the middle: the sign and Fluffy Stronkie
    sign = ban.crop((372, 4, 1262, 116)).resize((600, 76), Image.LANCZOS)
    img.paste(sign, ((N - 600) // 2, 300))
    draw_icon(img, 'chest', N / 2 - 60, 600, 5.0)
    draw_icon(img, 'dice', N / 2 + 110, 640, 3.5)
    draw_icon(img, 'coin', N / 2 + 60, 540, 3.0)
    draw_icon(img, 'question', N / 2 - 220, 600, 3.5)
    return img, rect, C, L

def tilted_hi(flat):
    OWH, OHH = 320 * S, 184 * S
    out = np.zeros((OHH, OWH, 3), np.uint8)
    bg = np.asarray(background_hi().resize((OWH, 186 * S)))[:OHH]
    out[:] = bg
    F = np.asarray(flat)
    N = F.shape[0]
    TOP, BOT, Y0, Y1, PWR = 210 * S, 316 * S, 18 * S, 176 * S, 0.72
    js = np.arange(Y0, Y1)
    t = (js - Y0) / (Y1 - Y0)
    wrow = TOP + (BOT - TOP) * t
    vrow = np.clip((N * (t ** (1 / PWR))).astype(int), 0, N - 1)
    for k, j in enumerate(js):
        x0 = OWH / 2 - wrow[k] / 2
        xs = np.arange(int(x0), int(x0 + wrow[k]))
        u = np.clip(((xs - x0) / wrow[k] * N).astype(int), 0, N - 1)
        out[j, xs] = F[vrow[k], u]
    img = Image.fromarray(out)
    d = ImageDraw.Draw(img)
    d.rectangle((OWH / 2 - BOT / 2, Y1, OWH / 2 + BOT / 2, Y1 + 5 * S), fill=(60, 35, 15))
    # soft shadow under the board
    return img, (TOP, BOT, Y0, Y1, PWR)

# ------------------------------------------------------------------ tokens (game order)
TOKENS = ['fluffy', 'ball', 'car', 'ghost', 'spaceship', 'pinball', 'ship', 'snake', 'robot', 'dice']
def token_hi(t):
    """48x28 at 4x on a key colour, standing with its feet on the bottom row"""
    w, h = 48 * S, 28 * S
    img = Image.new('RGB', (w, h), (255, 0, 255))
    key = Image.new('L', (w, h), 0)
    tmp = Image.new('RGB', (w, h), (0, 0, 0))
    # draw on black and on white; where both agree the pixel is solid
    a = Image.new('RGB', (w, h), (0, 0, 0)); b = Image.new('RGB', (w, h), (255, 255, 255))
    for im in (a, b):
        draw_icon(im, TOKENS[t], 16 * S, 14 * S, S * 0.9)
    diff = ImageChops.difference(a, b).convert('L')
    alpha = diff.point(lambda v: 255 - v)
    return a, alpha

# ------------------------------------------------------------------ palette
FIX = {0: (16, 10, 6), 1: (255, 250, 235), 3: (150, 145, 140), 4: (140, 85, 45), 5: (120, 195, 235), 6: (230, 95, 165),
       7: (240, 145, 45), 8: (215, 55, 45), 9: (240, 205, 50), 10: (55, 165, 75), 11: (45, 75, 170), 13: (255, 210, 95),
       15: (70, 115, 230), 17: (60, 30, 12), 18: (245, 235, 205), 19: (255, 240, 150)}
FREE = [i for i in range(32) if i not in FIX]

def a12(c): return tuple((v & 0xf0) | (v >> 4) for v in c)

def build_palette(samples):
    big = Image.new('RGB', (sum(s.width for s in samples), max(s.height for s in samples)))
    x = 0
    for s in samples:
        big.paste(s, (x, 0)); x += s.width
    # remove pixels close to the fixed colours, then median cut the rest
    arr = np.asarray(big).reshape(-1, 3).astype(int)
    fx = np.array(list(FIX.values()))
    dmin = ((arr[:, None, :] - fx[None, :, :]) ** 2).sum(2).min(1)
    rest = arr[dmin > 500]
    side = int(math.sqrt(len(rest))) or 1
    rest = rest[:side * side].reshape(side, side, 3).astype(np.uint8)
    q = Image.fromarray(rest).quantize(colors=len(FREE), method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    qp = q.getpalette()[:3 * len(FREE)]
    pal = [None] * 32
    for i, c in FIX.items(): pal[i] = a12(c)
    for k, i in enumerate(FREE): pal[i] = a12(tuple(qp[k * 3:k * 3 + 3]))
    return pal

def quantize(img, pal):
    p = Image.new('P', (1, 1))
    p.putpalette([v for c in pal for v in c] + list(pal[0]) * 224)
    a = np.asarray(img.convert('RGB').quantize(palette=p, dither=Image.Dither.NONE)).astype(np.uint8)
    a = a.copy(); a[a >= 32] = 0
    return a

def nearest(pal, rgb):
    return min(range(32), key=lambda i: sum((pal[i][k] - rgb[k]) ** 2 for k in range(3)))

# ------------------------------------------------------------------ crisp text at 1x
FONT8 = ImageFont.truetype(SANS_C, 8)
FONT7 = ImageFont.truetype(SANS_C, 7)
def text_1x(a, pal, x, y, s, font, rgb, center=True, shadow_rgb=None):
    im = Image.new('L', (a.shape[1], a.shape[0]), 0)
    d = ImageDraw.Draw(im); d.fontmode = '1'
    if center:
        x = x - d.textlength(s, font=font) / 2
    if shadow_rgb is not None:
        d.text((x + 1, y + 1), s, font=font, fill=255)
        a[np.asarray(im) > 0] = nearest(pal, shadow_rgb)
        im = Image.new('L', (a.shape[1], a.shape[0]), 0); d = ImageDraw.Draw(im); d.fontmode = '1'
    d.text((x, y), s, font=font, fill=255)
    a[np.asarray(im) > 0] = nearest(pal, rgb)

def down(img, w, h):
    return img.resize((w, h), Image.LANCZOS)

# ------------------------------------------------------------------ build everything
print('painting...')
tiles_hi = [tile_hi(s) for s in range(40)]
pics_hi = [picture_hi(s) for s in range(40)]
bg = down(background_hi(), 320, 186)
hud = down(hud_hi(), 320, 70)
par = down(parchment_hi(), 320, 178)
flat, rect, CC, LL = flat_board_hi()
tilt, geo = tilted_hi(flat)
tilt = down(tilt, 320, 184)
tok = []
for t in range(10):
    a, alpha = token_hi(t)
    tok.append((down(a, 48, 28), down(alpha.convert('RGB'), 48, 28).convert('L')))
tiles = [down(t, TW, TH) for t in tiles_hi]
pics = [down(p, 64, 48) for p in pics_hi]
logo = ban.crop((372, 4, 1262, 116)).resize((160, 24), Image.LANCZOS)

print('palette...')
pal = build_palette([bg, hud, par.crop((8, 0, 312, 178)), tilt] + tiles[:20] + pics[:10] + [t[0] for t in tok] + [logo])

bgq = quantize(bg, pal); hudq = quantize(hud, pal); parq = quantize(par, pal); tiltq = quantize(tilt, pal)
logoq = quantize(logo, pal)
tilesq = []
for s, t in enumerate(tiles):
    a = quantize(t, pal)
    names = NAMES[s]
    band = band_of(s)
    y = 17 if band else 10
    for i, n in enumerate(names):
        text_1x(a, pal, TW / 2, y + i * 8, n, FONT8 if i == 0 or len(names) == 1 else FONT7, (45, 28, 15))
    pr = price_of(s)
    if pr:
        text_1x(a, pal, TW / 2, 64, pr, FONT7, (120, 60, 20))
    tilesq.append(a)
picsq = [quantize(p, pal) for p in pics]
# token cookies: mask + 5 planes, 6 bytes x 28 rows
tokdata = bytearray()
for (im, al) in tok:
    q = quantize(im, pal)
    m = (np.asarray(al) > 110)
    mb = np.packbits(m.astype(np.uint8), axis=1)
    tokdata += mb.tobytes()
    for p in range(5):
        tokdata += np.packbits((((q >> p) & 1).astype(bool) & m).astype(np.uint8), axis=1).tobytes()
# over_pos
TOP, BOT, Y0, Y1, PWR = [g / S if i != 4 else g for i, g in enumerate(geo)]
pos = []
for sq in range(40):
    x, y, w, h = rect(sq)
    u, v = (x + w / 2) / 1024 * 256, (y + h / 2) / 1024 * 256
    t = (v / 256) ** PWR
    j = Y0 + t * (Y1 - Y0)
    rw = TOP + (BOT - TOP) * t
    pos.append((int(160 + (u - 128) / 256 * rw), int(j)))

def planes(a, n=5):
    out = bytearray()
    for p in range(n):
        out += np.packbits(((a >> p) & 1).astype(np.uint8), axis=1).tobytes()
    return out

C, H = ['/* generated by tools/gen_paint.py - do not edit */', '#include "paintgfx.h"'], []
def arr(name, data, typ='unsigned char'):
    C.append('const %s %s[%d] __attribute__((aligned(4))) = {' % (typ, name, len(data)))
    for i in range(0, len(data), 40): C.append('  ' + ','.join(str(v) for v in data[i:i + 40]) + ',')
    C.append('};')
    H.append('extern const %s %s[%d];' % (typ, name, len(data)))
arr('game_pal32', [((c[0] >> 4) << 8) | ((c[1] >> 4) << 4) | (c[2] >> 4) for c in pal], 'unsigned short')
arr('bg_img', planes(bgq)); H.append('#define BG_H 186')
strip = np.concatenate(tilesq + tilesq[:6], axis=1)
arr('strip_img', planes(strip)); H.append('#define TILE_W 64\n#define TILE_H 80\n#define STRIP_ROWB %d\n#define STRIP_PLANE (STRIP_ROWB * 80L)' % (strip.shape[1] // 8))
arr('pic_img', b''.join(planes(p) for p in picsq)); H.append('#define PIC_W 64\n#define PIC_H 48\n#define PIC_BYTES (8 * 48 * 5)')
arr('over_img', planes(tiltq)); H.append('#define OVER_W 320\n#define OVER_H 184')
arr('over_pos', [v for p in pos for v in p], 'short')
arr('hud_img', planes(hudq)); H.append('#define HUDIMG_H 70')
arr('parch_img', planes(parq)); H.append('#define PARCH_H 178')
arr('tok_img', tokdata); H.append('#define TOK_BYTES (6 * 28 * 6)')
arr('logo_img', planes(logoq)); H.append('#define LOGO_W 160\n#define LOGO_H 24')
open(os.path.join(OUTDIR, 'paintgfx.c'), 'w').write('\n'.join(C) + '\n')
open(os.path.join(OUTDIR, 'paintgfx.h'), 'w').write('/* generated by tools/gen_paint.py */\n#ifndef PAINTGFX_H\n#define PAINTGFX_H\n' + '\n'.join(H) + '\n#endif\n')

# colour names used by the code -> nearest palette index
NAMED = {'C_BLACK': (16, 10, 6), 'C_WHITE': (255, 250, 235), 'C_MINT': (196, 222, 196), 'C_GREY': (150, 145, 140), 'C_BROWN': (140, 85, 45),
         'C_LBLUE': (120, 195, 235), 'C_PINK': (230, 95, 165), 'C_ORANGE': (240, 145, 45), 'C_RED': (215, 55, 45), 'C_YELLOW': (240, 205, 50),
         'C_GREEN': (55, 165, 75), 'C_DBLUE': (45, 75, 170), 'C_SLATE': (100, 90, 85), 'C_GOLD': (255, 210, 95), 'C_WOOD': (150, 95, 50),
         'C_PBLUE': (70, 115, 230), 'C_DWOOD': (80, 45, 20), 'C_PYEL': (255, 240, 150), 'C_PRED': (240, 110, 90), 'C_LBLU2': (170, 220, 250),
         'C_DKBR': (60, 30, 12), 'C_CREAM': (245, 235, 205), 'C_MSHADE': (190, 170, 130), 'C_DKRED': (130, 25, 20), 'C_LWOOD': (190, 130, 70),
         'C_DKBLUE': (30, 40, 100), 'C_DSLATE': (60, 50, 45), 'C_DKGRN': (20, 90, 40), 'C_LGRN': (130, 210, 120), 'C_PARCH': (240, 226, 190),
         'C_INK': (45, 28, 15), 'C_BRASS': (200, 150, 60)}
P = ['/* generated by tools/gen_paint.py: the colour names -> nearest colour of the painted palette */', '#ifndef PALETTE_H', '#define PALETTE_H']
for n, rgb in NAMED.items():
    idx = FIX_KEY = None
    P.append('#define %s %d' % (n, nearest(pal, rgb)))
P.append('#endif')
open(os.path.join(OUTDIR, 'palette.h'), 'w').write('\n'.join(P) + '\n')

# previews
rgbp = np.array(pal, np.uint8)
prev = Image.new('RGB', (640, 1200), (40, 40, 40))
prev.paste(Image.fromarray(rgbp[np.concatenate(tilesq[:5], axis=1)]).resize((640, 160), Image.NEAREST), (0, 0))
prev.paste(Image.fromarray(rgbp[np.concatenate(tilesq[10:15], axis=1)]).resize((640, 160), Image.NEAREST), (0, 160))
prev.paste(Image.fromarray(rgbp[tiltq]).resize((640, 368), Image.NEAREST), (0, 320))
prev.paste(Image.fromarray(rgbp[np.concatenate(picsq[:5], axis=1)]).resize((640, 96), Image.NEAREST), (0, 690))
prev.paste(Image.fromarray(rgbp[hudq]).resize((640, 140), Image.NEAREST), (0, 790))
tk = np.concatenate([quantize(t[0], pal) * (np.asarray(t[1]) > 110) for t in tok], axis=1)
prev.paste(Image.fromarray(rgbp[tk]).resize((480 * 1, 28 * 1)).resize((640, 37), Image.NEAREST), (0, 940))
prev.paste(Image.fromarray(rgbp[bgq]).resize((640, 186 // 1), Image.NEAREST), (0, 985))
prev.save(os.path.join(ROOT, 'build', 'paint_preview.png'))
print('done, palette:', ' '.join('%x%x%x' % (c[0] >> 4, c[1] >> 4, c[2] >> 4) for c in pal))
