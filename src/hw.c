/* Stronkie's Opoly - hardware layer: system takeover, copper, sprites, input,
   files, random.  Created By Mark Stronks, Stronkie Soft (c) 2026
   The OS keeps running underneath (Forbid + own copper list), so the game can
   give the machine back for a moment to save to floppy and quits cleanly. */
#include "hw.h"
#include "assets.h"
#include "boardgfx.h"

/* OS stubs (crt0.s) */
void *OpenLibrary(const char *name, long ver);
void CloseLibrary(void *lib);
void *OpenResource(const char *name);
void Forbid(void);
void Permit(void);
void *FindTask(void *name);
void *WaitPort(void *port);
void *GetMsg(void *port);
void ReplyMsg(void *msg);
void LoadView(void *gfx, void *view);
void WaitTOF(void *gfx);
long DosOpen(void *dos, const char *name, long mode);
void DosClose(void *dos, long fh);
long DosRead(void *dos, long fh, void *buf, long len);
long DosWrite(void *dos, long fh, const void *buf, long len);
long AbleICR(void *res, long mask);
long SetICR(void *res, long mask);

static void *GfxBase, *DosBase, *CiaRes;
static void *oldview, *oldcop;
static void *wbmsg;
static u16 olddma;
u8 is_whdload;
static u8 taken;

/* chip memory */
static u8 screen_mem[PLANE * 5] __attribute__((section(".bss.chip"), aligned(8)));
static u8 back_mem[PLANE * 5] __attribute__((section(".bss.chip"), aligned(8)));
static u16 cop_game[1400] __attribute__((section(".bss.chip"), aligned(4)));
static u16 cop_title[160] __attribute__((section(".bss.chip"), aligned(4)));
#define SPRW (2 + TOKEN_H * 2 + 2)
static u16 spr_mem[8][SPRW] __attribute__((section(".bss.chip"), aligned(4)));
static u16 spr_empty[4] __attribute__((section(".bss.chip"), aligned(4)));

Surface scr_game, scr_title, scr_back, *surf;
static u16 *copbpl_game;

short MouseX = 160, MouseY = 128;
u8 mouse_moved;
u8 lmb, lmb_hit, rmb_hit, fire, fire_hit;
static u8 old_lmb, old_rmb, old_fire;
s8 joy_dx, joy_dy, joy_tap_x, joy_tap_y;
static short joy_rep;
u8 keydown[128];
u32 FrameCount;
static u8 oldmx, oldmy;
static u8 kq[16];
static short kq_h, kq_t;
static u8 last_tod;

extern void sound_tick(void);
extern void frame_hook(void);

void *memset(void *d, int c, unsigned long n) { u8 *p = d; while (n--) *p++ = c; return d; }
int strlen(const char *s) { int n = 0; while (*s++) n++; return n; }

#define game_pal game_pal32

static u16 *copsprites_game, *copcols_game;

static u8 cop_sky;
static u16 sky_col(int y) {
    /* the copper sky behind the view, the ticker and the HUD (colour 16) */
    static const u16 top[8] = { 0x102, 0x113, 0x214, 0x325, 0x436, 0x546, 0x755, 0x964 };
    if (y < 96) return top[(y * 8) / 96];
    if (y < 186) return 0x421;
    if (y < 196) return 0x112;
    return 0x223;
}
static u16 *cop_common(u16 *c, int np, u8 **planes, u16 **sprp, u16 **colp, const u16 *pal) {
    int i;
    *c++ = 0x100; *c++ = (np << 12) | 0x200;
    *c++ = 0x102; *c++ = 0;
    *c++ = 0x104; *c++ = 0x24;
    *c++ = 0x8e; *c++ = 0x2c81;
    *c++ = 0x90; *c++ = 0x2cc1;
    *c++ = 0x92; *c++ = 0x38;
    *c++ = 0x94; *c++ = 0xd0;
    *c++ = 0x108; *c++ = 0;
    *c++ = 0x10a; *c++ = 0;
    if (cop_sky) copbpl_game = c;
    for (i = 0; i < np; i++) {
        u32 a = (u32)planes[i];
        *c++ = 0xe0 + i * 4; *c++ = a >> 16;
        *c++ = 0xe2 + i * 4; *c++ = a & 0xffff;
    }
    *sprp = c;
    for (i = 0; i < 8; i++) {
        u32 a = (u32)spr_empty;
        *c++ = 0x120 + i * 4; *c++ = a >> 16;
        *c++ = 0x122 + i * 4; *c++ = a & 0xffff;
    }
    *colp = c;
    for (i = 0; i < 32; i++) { *c++ = 0x180 + i * 2; *c++ = pal[i]; }
    if (cop_sky) {
        u16 last = 0xffff;
        for (i = 0; i < 256; i++) {
            int v = 0x2c + i;
            u16 col = sky_col(i);
            if (i == 0) { pal = pal; }
            if (col == last && i != 0) continue;
            if (v == 0x100) { *c++ = 0xffdf; *c++ = 0xfffe; }
            if (v > 0xff && last != 0xffff && ((0x2c + i - 1) <= 0xff)) { *c++ = 0xffdf; *c++ = 0xfffe; }
            *c++ = ((v & 0xff) << 8) | 0x07; *c++ = 0xfffe;
            *c++ = 0x1a0; *c++ = col;
            if (i == 186) {   /* the ticker + HUD always come from the front screen */
                int k;
                for (k = 0; k < np; k++) {
                    u32 a = (u32)planes[k] + 186 * 40;
                    *c++ = 0xe0 + k * 4; *c++ = a >> 16;
                    *c++ = 0xe2 + k * 4; *c++ = a & 0xffff;
                }
            }
            last = col;
        }
    }
    *c++ = 0xffff; *c++ = 0xfffe;
    return c;
}

static void build_coppers(void) {
    u16 *sp, *cp;
    int i;
    for (i = 0; i < 5; i++) scr_game.pl[i] = screen_mem + i * PLANE;
    scr_game.np = 5;
    for (i = 0; i < 5; i++) scr_back.pl[i] = back_mem + i * PLANE;
    scr_back.np = 5;
    for (i = 0; i < 5; i++) scr_title.pl[i] = (u8 *)title_planes + i * PLANE;
    scr_title.np = 5;
    cop_sky = 1;
    cop_common(cop_game, 5, scr_game.pl, &copsprites_game, &copcols_game, game_pal);
    cop_sky = 0;
    cop_common(cop_title, 5, scr_title.pl, &sp, &cp, title_pal);
    /* game sprites: all 8 have their own buffer */
    for (i = 0; i < 8; i++) {
        u32 a = (u32)spr_mem[i];
        copsprites_game[i * 4 + 1] = a >> 16;
        copsprites_game[i * 4 + 3] = a & 0xffff;
        spr_mem[i][0] = 0; spr_mem[i][1] = 0;
        spr_mem[i][2] = 0; spr_mem[i][3] = 0;
    }
}

void set_palette_game(void) { int i; for (i = 0; i < 32; i++) copcols_game[i * 2 + 1] = game_pal[i]; }

/* which buffer the view (lines 0-185) shows: 0 front, 1 back */
void view_show(int back) {
    int i;
    for (i = 0; i < 5; i++) {
        u32 a = (u32)(back ? scr_back.pl[i] : scr_game.pl[i]);
        copbpl_game[i * 4 + 1] = a >> 16;
        copbpl_game[i * 4 + 3] = a & 0xffff;
    }
}
void show_game_screen(void) {
    view_show(0);
    surf = &scr_game;
    CUSTOML(0x80) = (u32)cop_game;
    CUSTOMW(0x88) = 0;
}
void show_title_screen(void) {
    surf = &scr_title;
    CUSTOML(0x80) = (u32)cop_title;
    CUSTOMW(0x88) = 0;
}

static void wait_line(int line) {
    while (((CUSTOML(4) >> 8) & 0x1ff) == (u32)line) ;
    while (((CUSTOML(4) >> 8) & 0x1ff) != (u32)line) ;
}

static void kbd_init(void) {
    CiaRes = OpenResource("ciaa.resource");
    if (CiaRes) { AbleICR(CiaRes, 0x08); SetICR(CiaRes, 0x08); }
}
static void kbd_exit(void) {
    if (CiaRes) { SetICR(CiaRes, 0x08); AbleICR(CiaRes, 0x88); }
}
static void kbd_poll(void) {
    int got;
    if (CiaRes) {
        got = SetICR(CiaRes, 0) & 8;
        if (got) SetICR(CiaRes, 0x08);
    } else got = CIAA_ICR & 8;
    if (got) {
        u8 c = ~CIAA_SDR;
        u8 k = (c >> 1) | (c << 7);
        u16 t;
        CIAA_CRA |= 0x40;                      /* handshake: about 85 us */
        t = CUSTOMW(6) & 0xff00;
        while ((CUSTOMW(6) & 0xff00) == t) ;
        t = CUSTOMW(6) & 0xff00;
        while ((CUSTOMW(6) & 0xff00) == t) ;
        CIAA_CRA &= ~0x40;
        if (k & 0x80) keydown[k & 0x7f] = 0;
        else {
            keydown[k] = 1;
            if (((kq_t + 1) & 15) != kq_h) { kq[kq_t] = k; kq_t = (kq_t + 1) & 15; }
        }
    }
}

int get_key(void) {
    int k;
    if (kq_h == kq_t) return -1;
    k = kq[kq_h]; kq_h = (kq_h + 1) & 15;
    return k;
}
void flush_input(void) { kq_h = kq_t; lmb_hit = rmb_hit = fire_hit = 0; joy_tap_x = joy_tap_y = 0; }

static void read_input(void) {
    u16 m = CUSTOMW(0x0a), j;
    s8 dx = (s8)((m & 0xff) - oldmx), dy = (s8)((m >> 8) - oldmy);
    u8 b, r, f;
    int jx, jy;
    oldmx = m & 0xff; oldmy = m >> 8;
    mouse_moved = 0;
    if (dx || dy) {
        MouseX += dx; MouseY += dy;
        if (MouseX < 0) MouseX = 0;
        if (MouseX > 318) MouseX = 318;
        if (MouseY < 0) MouseY = 0;
        if (MouseY > 254) MouseY = 254;
        mouse_moved = 1;
    }
    b = !(CIAA_PRA & 0x40);
    f = !(CIAA_PRA & 0x80);
    r = !(CUSTOMW(0x16) & 0x400);
    lmb = b;
    lmb_hit |= b && !old_lmb;
    rmb_hit |= r && !old_rmb;
    fire = f;
    fire_hit |= f && !old_fire;
    old_lmb = b; old_rmb = r; old_fire = f;
    j = CUSTOMW(0x0c);
    jx = (j & 2) ? 1 : (j & 0x200) ? -1 : 0;
    jy = (((j >> 1) ^ j) & 1) ? 1 : (((j >> 1) ^ j) & 0x100) ? -1 : 0;
    if (keydown[K_LEFT]) jx = -1;
    if (keydown[K_RIGHT]) jx = 1;
    if (keydown[K_UP]) jy = -1;
    if (keydown[K_DOWN]) jy = 1;
    if (jx != joy_dx || jy != joy_dy) {
        joy_rep = 14;
        if (jx) joy_tap_x = jx;
        if (jy) joy_tap_y = jy;
    } else if (jx || jy) {
        if (--joy_rep <= 0) { joy_rep = 5; if (jx) joy_tap_x = jx; if (jy) joy_tap_y = jy; }
    }
    joy_dx = jx; joy_dy = jy;
}

void wait_frame(void) {
    u8 tod;
    int n;
    wait_line(300);
    FrameCount++;
    kbd_poll();
    read_input();
    /* music keeps its tempo even when a frame took longer */
    tod = CIAA_TODLO;
    n = (u8)(tod - last_tod);
    last_tod = tod;
    if (n < 1) n = 1;
    if (n > 4) n = 4;
    while (n--) sound_tick();
    if (surf == &scr_game) sprite_pos(0, MouseX, MouseY);
    frame_hook();
}

/* ---------------- sprites ---------------- */
static u8 ptr_on;
void sprite_pos(int spr, int x, int y) {
    u16 *s = spr_mem[spr];
    int vs, ve, hs;
    if (spr == 0 && !ptr_on) y = -100;
    if (y < -40) { s[0] = 0; s[1] = 0; return; }
    vs = y + 0x2c; ve = vs + TOKEN_H; hs = x + 128;
    s[0] = ((vs & 0xff) << 8) | ((hs >> 1) & 0xff);
    s[1] = ((ve & 0xff) << 8) | ((vs >> 8) & 1) << 2 | ((ve >> 8) & 1) << 1 | (hs & 1);
}
void sprite_set_token(int spr, int token) {
    const u16 *g = token < 0 ? pointer_gfx : token_gfx + token * TOKEN_H * 2;
    u16 *s = spr_mem[spr] + 2;
    int i;
    for (i = 0; i < TOKEN_H * 2; i++) s[i] = g[i];
    s[TOKEN_H * 2] = 0; s[TOKEN_H * 2 + 1] = 0;
}
void sprite_set_gfx(int spr, const u16 *g) {
    u16 *s = spr_mem[spr] + 2;
    int i;
    for (i = 0; i < TOKEN_H * 2; i++) s[i] = g[i];
}
void pointer_show(int on) { ptr_on = on; sprite_pos(0, MouseX, MouseY); }

/* ---------------- system ---------------- */
int sys_takeover(void) {
    if (!GfxBase) {
        struct Proc { u8 pad[172]; long cli; } *me;
        GfxBase = OpenLibrary("graphics.library", 0);
        DosBase = OpenLibrary("dos.library", 0);
        if (!GfxBase || !DosBase) return 0;
        me = FindTask(0);
        if (me && me->cli == 0) {              /* started from Workbench */
            WaitPort((u8 *)me + 92);
            wbmsg = GetMsg((u8 *)me + 92);
        }
        is_whdload = OpenResource("ciaa.resource") == 0;
        build_coppers();
        oldview = *(void **)((u8 *)GfxBase + 34);
        oldcop = *(void **)((u8 *)GfxBase + 38);
        olddma = CUSTOMW(0x02);
    }
    LoadView(GfxBase, 0);
    WaitTOF(GfxBase);
    WaitTOF(GfxBase);
    Forbid();
    kbd_init();
    wait_line(300);
    CUSTOMW(0x96) = 0x0020;                     /* sprites off while switching */
    if (surf == &scr_title) show_title_screen(); else show_game_screen();
    CUSTOMW(0x96) = 0x83e0;                     /* bitplanes, copper, blitter, sprites */
    oldmx = CUSTOMW(0x0a) & 0xff; oldmy = CUSTOMW(0x0a) >> 8;
    last_tod = CIAA_TODLO;
    taken = 1;
    return 1;
}

void sys_release(void) {
    if (!taken) return;
    extern void sound_off(void);
    sound_off();
    wait_line(300);
    CUSTOMW(0x96) = 0x0020;
    if (oldcop) { CUSTOML(0x80) = (u32)oldcop; CUSTOMW(0x88) = 0; }
    CUSTOMW(0x96) = 0x8000 | (olddma & 0x3ff);
    kbd_exit();
    Permit();
    LoadView(GfxBase, oldview);
    WaitTOF(GfxBase);
    WaitTOF(GfxBase);
    taken = 0;
}

void sys_shutdown(void) {
    sys_release();
    if (wbmsg) { Forbid(); ReplyMsg(wbmsg); }
    if (DosBase) CloseLibrary(DosBase);
    if (GfxBase) CloseLibrary(GfxBase);
}

/* ---------------- files ---------------- */
int file_save(const char *name, const void *data, long len) {
    long fh, n = -1;
    sys_release();
    fh = DosOpen(DosBase, name, 1006);
    if (fh) { n = DosWrite(DosBase, fh, data, len); DosClose(DosBase, fh); }
    sys_takeover();
    return n == len;
}
long file_load(const char *name, void *data, long len) {
    long fh, n = -1;
    sys_release();
    fh = DosOpen(DosBase, name, 1005);
    if (fh) { n = DosRead(DosBase, fh, data, len); DosClose(DosBase, fh); }
    sys_takeover();
    return n;
}

/* ---------------- random ---------------- */
static u32 rs = 0x2545f491;
void rnd_seed(u32 s) { rs ^= s; if (!rs) rs = 1; }
u16 rnd(void) {
    rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5;
    return (u16)(rs >> 8);
}
int rndn(int n) { return n > 0 ? (int)((u32)rnd() % (u32)n) : 0; }
