/* STRONKIE-OPOLY - drawing on the bitplanes (CPU, no OS)
   Created By Mark Stronks, Stronkie Soft (c) 2026 */
#include "hw.h"
#include "gfx.h"
#include "assets.h"

static const u8 lmask[8] = {0xff, 0x7f, 0x3f, 0x1f, 0x0f, 0x07, 0x03, 0x01};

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
    for (p = 0; p < surf->np; p++) {
        u8 *row = surf->pl[p] + y * ROWB;
        int on = (col >> p) & 1;
        for (r = 0; r < h; r++, row += ROWB) {
            if (b0 == b1) {
                if (on) row[b0] |= m0; else row[b0] &= ~m0;
            } else {
                if (on) row[b0] |= m0; else row[b0] &= ~m0;
                for (b = b0 + 1; b < b1; b++) row[b] = on ? 0xff : 0;
                if (on) row[b1] |= m1; else row[b1] &= ~m1;
            }
        }
    }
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

static int fold(int c) {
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

void draw_text(int x, int y, const char *s, int fg, int bg) {
    while (*s) { draw_char(x, y, *s++, fg, bg); x += 8; }
}

void draw_text_c(int cx, int y, const char *s, int fg, int bg) {
    draw_text(cx - strlen(s) * 4, y, s, fg, bg);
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
        const u8 *g = font3 + fold(*s) * 5;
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

/* raised button */
void draw_button(int x, int y, int w, int h, const char *label, int state) {
    int bg = state == 2 ? 13 : 1, fg = state == 0 ? 3 : 0;
    fill_rect(x + 1, y + 1, w - 2, h - 2, bg);
    frame_rect(x, y, w, h, 0);
    fill_rect(x + 1, y + h - 2, w - 2, 1, state == 2 ? 7 : 3);
    draw_text_c(x + w / 2, y + (h - 8) / 2, label, fg, -1);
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

void str_upper(char *s) { for (; *s; s++) if (*s >= 'a' && *s <= 'z') *s -= 32; }
