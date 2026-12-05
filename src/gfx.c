/* Stronkie's Opoly - drawing on the bitplanes (CPU, no OS)
   Created By Mark Stronks, Stronkie Soft (c) 2026 */
#include "hw.h"
#include "gfx.h"
#include "assets.h"

static const u8 lmask[8] = {0xff, 0x7f, 0x3f, 0x1f, 0x0f, 0x07, 0x03, 0x01};

void fill_core(u8 *dst, long rows, long inner, long m0, long m1, long on);
void fill_rect(int x, int y, int w, int h, int col) {
    int p, r, x2, b0, b1, b;
    u8 m0, m1;
    if (w <= 0 || h <= 0) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > SCR_W) w = SCR_W - x;
    if (y + h > SCR_H) h = SCR_H - y;
    if (w <= 0 || h <= 0) return;
    x2 = x + w - 1;
    b0 = x >> 3; b1 = x2 >> 3;
    m0 = lmask[x & 7];
    m1 = (u8)(0xff << (7 - (x2 & 7)));
    if (b0 == b1) { m0 &= m1; }
    if (x == 0 && w == SCR_W) {
        for (p = 0; p < surf->np; p++) fast_fill40(surf->pl[p] + y * ROWB, h, (col >> p) & 1 ? 0xffffffffUL : 0);
        return;
    }
    for (p = 0; p < surf->np; p++)
        fill_core(surf->pl[p] + y * ROWB + b0, h, b0 == b1 ? 0 : b1 - b0 - 1, m0, b0 == b1 ? 0 : m1, (col >> p) & 1);
    (void)r; (void)b;
}

void xor_rect(int x, int y, int w, int h, int mask) {
    int p, r, c;
    for (p = 0; p < surf->np; p++) {
        if (!((mask >> p) & 1)) continue;
        for (r = y; r < y + h; r++) {
            u8 *row = surf->pl[p] + r * ROWB;
            for (c = x; c < x + w; c++) row[c >> 3] ^= 0x80 >> (c & 7);
        }
    }
}

void frame_rect(int x, int y, int w, int h, int col) {
    fill_rect(x, y, w, 1, col);
    fill_rect(x, y + h - 1, w, 1, col);
    fill_rect(x, y, 1, h, col);
    fill_rect(x + w - 1, y, 1, h, col);
}

void xor_frame(int x, int y, int w, int h, int mask, int t) {
    xor_rect(x, y, w, t, mask);
    xor_rect(x, y + h - t, w, t, mask);
    xor_rect(x, y + t, t, h - 2 * t, mask);
    xor_rect(x + w - t, y + t, t, h - 2 * t, mask);
}

void put_pixel(int x, int y, int col) {
    int p;
    u8 m = 0x80 >> (x & 7);
    int o = y * ROWB + (x >> 3);
    if ((unsigned)x >= SCR_W || (unsigned)y >= SCR_H) return;
    for (p = 0; p < surf->np; p++) {
        if ((col >> p) & 1) surf->pl[p][o] |= m; else surf->pl[p][o] &= ~m;
    }
}

/* one 8 bit wide glyph row pattern at any x */
static void put_bits(int x, int y, u8 bits, int fg, int bg) {
    int p, o = y * ROWB + (x >> 3), sh = x & 7;
    u16 b = (u16)bits << (8 - sh);
    u16 m = (u16)0xff << (8 - sh);
    for (p = 0; p < surf->np; p++) {
        u8 *a = surf->pl[p] + o;
        u16 v = ((u16)a[0] << 8) | (sh ? a[1] : 0);
        int f = (fg >> p) & 1, g = (bg >> p) & 1;
        if (bg < 0) {
            if (f) v |= b; else v &= ~b;
        } else {
            v &= ~m;
            if (f) v |= b;
            if (g) v |= m & ~b;
        }
        a[0] = v >> 8;
        if (sh) a[1] = v & 0xff;
    }
}

/* glyph number in font8: 32..95, then a..z (also reached through codes 128..153) */
static int fold(int c) {
    c &= 0xff;
    if (c >= 128 && c < 154) return 64 + (c - 128);
    if (c >= 'a' && c <= 'z') return 64 + (c - 'a');
    if (c < 32 || c > 95) c = '?';
    return c - 32;
}
/* the 3x5 font has capitals only */
static int fold_up(int c) {
    c &= 0xff;
    if (c >= 128 && c < 154) c = 'A' + (c - 128);
    if (c >= 'a' && c <= 'z') c -= 32;
    if (c < 32 || c > 95) c = '?';
    return c - 32;
}

void draw_char(int x, int y, int c, int fg, int bg) {
    const u8 *g = font8 + fold(c) * 8;
    int p, r, sh = x & 7;
    u8 *base;
    if ((unsigned)x > SCR_W - 8 || (unsigned)y > SCR_H - 8) return;
    base = (u8 *)0 + y * ROWB + (x >> 3);
    for (p = 0; p < surf->np; p++) {
        u8 *a = surf->pl[p] + (long)base;
        int f = (fg >> p) & 1, gg = bg >= 0 && ((bg >> p) & 1);
        if (!sh) {
            for (r = 0; r < 8; r++, a += ROWB) {
                u8 b = g[r];
                if (bg < 0) { if (f) *a |= b; else *a &= ~b; }
                else *a = (f ? b : 0) | (gg ? (u8)~b : 0);
            }
        } else {
            u8 m0 = 0xff >> sh, m1 = (u8)(0xff << (8 - sh));
            for (r = 0; r < 8; r++, a += ROWB) {
                u8 b0 = g[r] >> sh, b1 = (u8)(g[r] << (8 - sh));
                if (bg < 0) {
                    if (f) { a[0] |= b0; a[1] |= b1; } else { a[0] &= ~b0; a[1] &= ~b1; }
                } else {
                    a[0] = (a[0] & ~m0) | (f ? b0 : 0) | (gg ? (m0 & ~b0) : 0);
                    a[1] = (a[1] & ~m1) | (f ? b1 : 0) | (gg ? (m1 & ~b1) : 0);
                }
            }
        }
    }
}

/* proportional spacing (V0.4): every glyph gets its own width */
static u8 gl_left[96], gl_adv[96], gl_done;
static void glyph_metrics(void) {
    int n, r, c;
    for (n = 0; n < 90; n++) {
        const u8 *g = font8 + n * 8;
        int lo = 8, hi = -1;
        for (r = 0; r < 8; r++) for (c = 0; c < 8; c++) if (g[r] & (0x80 >> c)) { if (c < lo) lo = c; if (c > hi) hi = c; }
        if (hi < 0) { gl_left[n] = 0; gl_adv[n] = 4; }
        else { gl_left[n] = lo; gl_adv[n] = hi - lo + 2; }
    }
    gl_done = 1;
}
int text_w(const char *s) {
    int w = 0;
    if (!gl_done) glyph_metrics();
    while (*s) w += gl_adv[fold(*s++)];
    return w ? w - 1 : 0;
}
void draw_text(int x, int y, const char *s, int fg, int bg) {
    if (!gl_done) glyph_metrics();
    if (bg >= 0) fill_rect(x, y, text_w(s) + 1, 8, bg);
    while (*s) {
        int g = fold(*s);
        draw_char(x - gl_left[g], y, *s++, fg, -1);
        x += gl_adv[g];
    }
}

void draw_text_c(int cx, int y, const char *s, int fg, int bg) {
    draw_text(cx - text_w(s) / 2, y, s, fg, bg);
}

void draw_text_shadow(int x, int y, const char *s, int fg, int sh) {
    draw_text(x + 1, y + 1, s, sh, -1);
    draw_text(x, y, s, fg, -1);
}

/* 2x scaled text */
void draw_big(int x, int y, const char *s, int fg, int sh) {
    for (; *s; s++, x += 16) {
        const u8 *g = font8 + fold(*s) * 8;
        int r, c;
        for (r = 0; r < 8; r++)
            for (c = 0; c < 8; c++)
                if (g[r] & (0x80 >> c)) {
                    if (sh >= 0) { fill_rect(x + c * 2 + 1, y + r * 2 + 1, 2, 2, sh); }
                }
        for (r = 0; r < 8; r++)
            for (c = 0; c < 8; c++)
                if (g[r] & (0x80 >> c)) fill_rect(x + c * 2, y + r * 2, 2, 2, fg);
    }
}

void draw_mini(int x, int y, const char *s, int fg) {
    for (; *s; s++, x += 4) {
        const u8 *g = font3 + fold_up(*s) * 5;
        int r, c;
        for (r = 0; r < 5; r++)
            for (c = 0; c < 3; c++)
                if (g[r] & (0x80 >> c)) put_pixel(x + c, y + r, fg);
    }
}
void draw_mini_c(int cx, int y, const char *s, int fg) {
    int w = strlen(s) * 4 - 1;
    draw_mini(cx - w / 2, y, s, fg);
}

/* a token picture on the playfield: outline black, white, body colour */
void draw_token_icon(int x, int y, int token, int body) {
    const u16 *g = token_gfx + token * TOKEN_H * 2;
    int r, c;
    for (r = 0; r < TOKEN_H; r++) {
        u16 a = g[r * 2], b = g[r * 2 + 1];
        for (c = 0; c < 16; c++) {
            int v = ((a >> (15 - c)) & 1) | (((b >> (15 - c)) & 1) << 1);
            if (v) put_pixel(x + c, y + r, v == 1 ? 0 : v == 2 ? 1 : body);
        }
    }
}

/* copy a rectangle out of a planar picture (src_w pixels wide, a multiple of 8,
   src_h lines, planes one after another); sx and dx must have the same bit offset */
void copy_img(const u8 *src, int src_w, int src_h, int sx, int sy, int dx, int dy, int w, int h) {
    int p, r, b0 = dx >> 3, b1 = (dx + w - 1) >> 3, sb0 = sx >> 3, sw = src_w >> 3, b;
    u8 m0 = 0xff >> (dx & 7), m1 = (u8)(0xff << (7 - ((dx + w - 1) & 7)));
    if (b0 == b1) m0 &= m1;
    if (!(dx & 15) && !(w & 15) && !(sx & 15) && !(sw & 1)) {
        /* fast path: whole words */
        int nl = w >> 5, nw = (w >> 4) & 1;
        for (p = 0; p < surf->np && p < 5; p++) {
            const u8 *s = src + (long)p * sw * src_h + (long)sy * sw + sb0;
            u8 *d = surf->pl[p] + dy * ROWB + b0;
            for (r = 0; r < h; r++, s += sw, d += ROWB) {
                const u32 *ls = (const u32 *)s;
                u32 *ld = (u32 *)d;
                for (b = 0; b < nl; b++) *ld++ = *ls++;
                if (nw) *(u16 *)ld = *(const u16 *)ls;
            }
        }
        return;
    }
    for (p = 0; p < surf->np && p < 5; p++) {
        const u8 *s = src + (long)p * sw * src_h + (long)sy * sw + sb0;
        u8 *d = surf->pl[p] + dy * ROWB + b0;
        for (r = 0; r < h; r++, s += sw, d += ROWB) {
            if (b0 == b1) { d[0] = (d[0] & ~m0) | (s[0] & m0); continue; }
            d[0] = (d[0] & ~m0) | (s[0] & m0);
            for (b = 1; b < b1 - b0; b++) d[b] = s[b];
            d[b1 - b0] = (d[b1 - b0] & ~m1) | (s[b1 - b0] & m1);
        }
    }
}

void draw_token_big(int x, int y, int token, int body, int scale) {
    const u16 *g = token_gfx + token * TOKEN_H * 2;
    int r, c;
    for (r = 0; r < TOKEN_H; r++) {
        u16 a = g[r * 2], b = g[r * 2 + 1];
        for (c = 0; c < 16; c++) {
            int v = ((a >> (15 - c)) & 1) | (((b >> (15 - c)) & 1) << 1);
            if (v) fill_rect(x + c * scale, y + r * scale, scale, scale, v == 1 ? 0 : v == 2 ? 1 : body);
        }
    }
}

/* a 1 bit mask (wbytes per line) drawn in one colour at any x */
void put_mask(int x, int y, const u8 *m, int wbytes, int h, int col) {
    int p, r, b, sh = x & 7, bx = x >> 3;
    for (r = 0; r < h; r++) {
        int yy = y + r;
        if ((unsigned)yy >= SCR_H) { m += wbytes; continue; }
        for (b = 0; b <= wbytes; b++) {
            u8 v = (b < wbytes ? m[b] >> sh : 0) | (b > 0 && sh ? (u8)(m[b - 1] << (8 - sh)) : 0);
            int xx = bx + b;
            if (!v || xx < 0 || xx >= ROWB) continue;
            for (p = 0; p < surf->np; p++) {
                u8 *d = surf->pl[p] + yy * ROWB + xx;
                if ((col >> p) & 1) *d |= v; else *d &= ~v;
            }
        }
        m += wbytes;
    }
}

/* 50% checker of two colours */
void dither_rect(int x, int y, int w, int h, int c1, int c2) {
    int r, c;
    fill_rect(x, y, w, h, c1);
    for (r = 0; r < h; r++)
        for (c = (r & 1); c < w; c += 2) put_pixel(x + c, y + r, c2);
}

void bevel(int x, int y, int w, int h, int face, int light, int dark) {
    fill_rect(x, y, w, h, face);
    fill_rect(x, y, w, 1, light); fill_rect(x, y, 1, h, light);
    fill_rect(x, y + h - 1, w, 1, dark); fill_rect(x + w - 1, y, 1, h, dark);
}

/* raised button: 0 off, 1 on, 2 focused */
void draw_button(int x, int y, int w, int h, const char *label, int state) {
    /* focused: red lacquer, on: cream ivory, off: dull */
    int face = state == 2 ? C_RED : state == 1 ? C_CREAM : C_MSHADE;
    fill_rect(x + 2, y + 2, w, h, C_DKBR);                 /* shadow */
    fill_rect(x + 1, y, w - 2, h, C_BLACK); fill_rect(x, y + 1, w, h - 2, C_BLACK);
    fill_rect(x + 1, y + 1, w - 2, h - 2, face);
    fill_rect(x + 2, y + 1, w - 4, 2, state == 2 ? C_PRED : C_WHITE);
    fill_rect(x + 2, y + h - 3, w - 4, 1, state == 2 ? C_DKRED : C_MSHADE);
    if (state == 2) draw_text_c(x + w / 2 + 1, y + (h - 8) / 2 + 1, label, C_DKRED, -1);
    draw_text_c(x + w / 2, y + (h - 8) / 2, label, state == 2 ? C_WHITE : state == 1 ? C_INK : C_GREY, -1);
}

/* ---------------- tiny printf ---------------- */
#include <stdarg.h>
static char *put_num(char *d, long v) {
    char t[12];
    int n = 0;
    if (v < 0) { *d++ = '-'; v = -v; }
    do { t[n++] = '0' + (int)(v % 10); v /= 10; } while (v);
    while (n) *d++ = t[--n];
    return d;
}
char *sfmt(char *buf, const char *f, ...) {
    va_list ap;
    char *d = buf;
    va_start(ap, f);
    while (*f) {
        if (*f == '%') {
            f++;
            if (*f == 'd') d = put_num(d, va_arg(ap, int));
            else if (*f == 'l') d = put_num(d, va_arg(ap, long));
            else if (*f == 's') { const char *s = va_arg(ap, const char *); while (*s) *d++ = *s++; }
            else if (*f == 'c') *d++ = (char)va_arg(ap, int);
            else *d++ = *f;
            f++;
        } else *d++ = *f++;
    }
    *d = 0;
    va_end(ap);
    return buf;
}

void str_upper(char *s) { (void)s; }   /* V0.4: text keeps its normal case */
