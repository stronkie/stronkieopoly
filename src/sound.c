/* Stronkie's Opoly - chiptune player (3 channels) + sound effects (channel 4)
   Created By Mark Stronks, Stronkie Soft (c) 2026
   Own small sequencer: lead (square), bass (triangle), drums (kick/snare/hat). */
#include "hw.h"
#include "assets.h"
#include "sound.h"

static const u16 periods[37] = { 0,
    856, 808, 762, 720, 678, 640, 604, 570, 538, 508, 480, 453,
    428, 404, 381, 360, 340, 320, 302, 285, 269, 254, 240, 226,
    214, 202, 190, 180, 170, 160, 151, 143, 135, 127, 120, 113 };

u8 music_on = 1, sfx_on = 1;
static int song = -1, row, tick, speed;
static const u8 *s_lead, *s_bass, *s_drums;
static int s_rows;
static short vol_lead, vol_bass;
#define MUSIC_VOL 38

typedef struct { const u8 *ptr; u16 len; u8 oneshot; } Smp;
static Smp smp[8];

static void init_smp(void) {
    smp[1].ptr = smp_square; smp[1].len = 16;
    smp[2].ptr = smp_sq25; smp[2].len = 16;
    smp[3].ptr = smp_tri; smp[3].len = 16;
    smp[4].ptr = smp_kick; smp[4].len = SMP_LEN_KICK / 2; smp[4].oneshot = 1;
    smp[5].ptr = smp_snare; smp[5].len = SMP_LEN_SNARE / 2; smp[5].oneshot = 1;
    smp[6].ptr = smp_hat; smp[6].len = SMP_LEN_HAT / 2; smp[6].oneshot = 1;
    smp[7].ptr = smp_noise; smp[7].len = 256;
}

/* channel start requests for this tick */
static u8 start_mask, oneshot_mask;
static void ch_start(int ch, int s, int per, int vol) {
    volatile u16 *a = (volatile u16 *)(0xdff0a0 + ch * 16);
    if (!smp[1].ptr) init_smp();
    CUSTOMW(0x96) = 1 << ch;
    *(volatile u32 *)a = (u32)smp[s].ptr;
    a[2] = smp[s].len;
    a[3] = per;
    a[4] = vol;
    start_mask |= 1 << ch;
    if (smp[s].oneshot) oneshot_mask |= 1 << ch; else oneshot_mask &= ~(1 << ch);
}
static void ch_vol(int ch, int vol) { *(volatile u16 *)(0xdff0a8 + ch * 16) = vol; }
static void ch_per(int ch, int per) { *(volatile u16 *)(0xdff0a6 + ch * 16) = per; }

static void lines(int n) {
    while (n--) {
        u16 t = CUSTOMW(6) & 0xff00;
        while ((CUSTOMW(6) & 0xff00) == t) ;
    }
}
static void commit(void) {
    int ch;
    if (!start_mask) return;
    lines(2);
    CUSTOMW(0x96) = 0x8200 | start_mask;
    if (oneshot_mask & start_mask) {
        lines(2);
        for (ch = 0; ch < 4; ch++) if (oneshot_mask & start_mask & (1 << ch)) {
            volatile u16 *a = (volatile u16 *)(0xdff0a0 + ch * 16);
            *(volatile u32 *)a = (u32)smp_silence;
            a[2] = 2;
        }
    }
    start_mask = 0;
}

void music_play(int s) {
    song = s;
    row = 0; tick = 0;
    if (s == 0) { s_lead = song0_lead; s_bass = song0_bass; s_drums = song0_drums; s_rows = SONG0_ROWS; speed = 6; }
    else { s_lead = song1_lead; s_bass = song1_bass; s_drums = song1_drums; s_rows = SONG1_ROWS; speed = 8; }
    CUSTOMW(0x96) = 7;
}
void music_stop(void) { song = -1; CUSTOMW(0x96) = 7; }

/* ---------------- sound effects ---------------- */
typedef struct { u8 smp; u16 per; u8 vol; u8 frames; } Step;
static const Step fx_click[] = { {1, 254, 40, 2}, {0, 0, 0, 0} };
static const Step fx_step[] = { {3, 320, 48, 2}, {0, 400, 30, 1}, {0, 0, 0, 0} };
static const Step fx_coin[] = { {1, 170, 44, 3}, {0, 127, 44, 3}, {0, 127, 28, 3}, {0, 127, 14, 2}, {0, 0, 0, 0} };
static const Step fx_buy[] = { {1, 254, 44, 3}, {0, 202, 44, 3}, {0, 170, 44, 3}, {0, 127, 48, 6}, {0, 127, 24, 3}, {0, 0, 0, 0} };
static const Step fx_pay[] = { {2, 202, 44, 3}, {0, 254, 44, 3}, {0, 302, 44, 3}, {0, 381, 40, 6}, {0, 381, 20, 3}, {0, 0, 0, 0} };
static const Step fx_jail[] = { {2, 170, 48, 4}, {0, 214, 48, 4}, {0, 254, 48, 4}, {0, 320, 48, 4}, {0, 404, 48, 4}, {0, 508, 48, 8}, {0, 508, 20, 4}, {0, 0, 0, 0} };
static const Step fx_card[] = { {6, 300, 40, 2}, {6, 250, 40, 2}, {6, 200, 40, 2}, {6, 160, 40, 2}, {0, 0, 0, 0} };
static const Step fx_error[] = { {2, 640, 48, 6}, {0, 0, 0, 2}, {2, 640, 48, 6}, {0, 0, 0, 0} };
static const Step fx_dice[] = { {5, 190, 40, 3}, {5, 240, 36, 3}, {5, 210, 40, 3}, {5, 260, 34, 3},
                                {5, 200, 40, 3}, {5, 230, 36, 3}, {5, 180, 40, 3}, {5, 250, 30, 3}, {4, 260, 48, 4}, {0, 0, 0, 0} };
static const Step fx_build[] = { {4, 220, 64, 4}, {1, 254, 40, 3}, {0, 190, 40, 4}, {0, 0, 0, 0} };
static const Step fx_win[] = { {1, 214, 48, 6}, {0, 170, 48, 6}, {0, 143, 48, 6}, {0, 107 + 6, 48, 14}, {0, 143, 44, 6}, {0, 113, 48, 20}, {0, 113, 24, 6}, {0, 0, 0, 0} };
static const Step fx_auction[] = { {1, 180, 44, 3}, {0, 0, 0, 2}, {1, 180, 44, 3}, {0, 0, 0, 0} };
static const Step *const fx_tab[] = { fx_click, fx_step, fx_coin, fx_buy, fx_pay, fx_jail, fx_card, fx_error, fx_dice, fx_build, fx_win, fx_auction };
static const Step *fx_cur;
static int fx_left;

void sfx(int id) {
    if (!sfx_on) return;
    fx_cur = fx_tab[id];
    fx_left = 0;
}

static void fx_tick(void) {
    if (!fx_cur) return;
    if (fx_left > 0) { fx_left--; if (fx_left) return; fx_cur++; }
    if (!fx_cur->frames) { fx_cur = 0; ch_vol(3, 0); CUSTOMW(0x96) = 8; return; }
    if (fx_cur->smp) ch_start(3, fx_cur->smp, fx_cur->per, fx_cur->vol);
    else { ch_per(3, fx_cur->per ? fx_cur->per : 400); ch_vol(3, fx_cur->vol); }
    fx_left = fx_cur->frames;
}

void sound_tick(void) {
    if (song >= 0 && music_on) {
        if (tick == 0) {
            u8 n = s_lead[row], b = s_bass[row], d = s_drums[row];
            if (n) { ch_start(0, 1, periods[n], vol_lead = 50); }
            if (b) { ch_start(1, 3, periods[b], vol_bass = 60); }
            if (d == 1) ch_start(2, 4, 300, MUSIC_VOL + 10);
            else if (d == 2) ch_start(2, 5, 250, MUSIC_VOL);
            else if (d == 3) ch_start(2, 6, 180, MUSIC_VOL / 2);
            if (++row >= s_rows) row = 0;
        }
        if (vol_lead > 26) vol_lead -= 2;
        if (vol_bass > 34) vol_bass -= 1;
        ch_vol(0, vol_lead * MUSIC_VOL / 64);
        ch_vol(1, vol_bass * MUSIC_VOL / 64);
        if (++tick >= speed) tick = 0;
    } else if (song >= 0 && !music_on) {
        ch_vol(0, 0); ch_vol(1, 0); ch_vol(2, 0);
    }
    fx_tick();
    commit();
}

void sound_off(void) {
    CUSTOMW(0x96) = 0x000f;
    ch_vol(0, 0); ch_vol(1, 0); ch_vol(2, 0); ch_vol(3, 0);
}
