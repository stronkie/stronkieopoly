/* Stronkie's Opoly - Amiga 500 - Created By Mark Stronks, Stronkie Soft (c) 2026
   Start, title screen, player setup, in-game menu, pause, save/load. */
#include "game.h"
#include "gfx.h"
#include "sound.h"
#include "assets.h"

#define SAVE_NAME "StronkieOpoly.save"
extern u8 paused;
void new_game(void);

/* title screen colours */
#define T_BLACK 0
#define T_WHITE 1
#define T_GOLD 2
#define T_NAVY 3
#define T_ORANGE 4
#define T_LBLUE 5
#define MENU_TOP (TITLE_MENU_Y - 2)
#define MENU_BOT (TITLE_LOGO_Y - 8)

static u8 in_menu;

int poll_global(void) {
    int k = get_key();
    if (k < 0) return -1;
    if (k == K_P && in_game && !in_menu) { pause_screen(); return -1; }
    if (k == K_ESC && in_game && !in_menu) { ingame_menu(); return -1; }
    if (k == K_B && in_game && !in_menu) { view_peek(); return -1; }
    if (k == K_M) { music_on ^= 1; return -1; }
    if (k == K_S && !in_menu) { sfx_on ^= 1; return -1; }
    return k;
}

static void title_clear_menu(void) {
    fill_rect(0, MENU_TOP, 320, MENU_BOT - MENU_TOP, T_NAVY);
}

static void title_credits(void) {
    int x = 176, y = TITLE_LOGO_Y + 2;
    fill_rect(x - 4, y - 2, 320 - x + 4, 44, T_NAVY);
    draw_text_shadow(x, y, "CREATED BY", T_WHITE, T_BLACK);
    draw_text_shadow(x, y + 10, "MARK STRONKS,", T_WHITE, T_BLACK);
    draw_text_shadow(x, y + 20, "STRONKIE SOFT", T_GOLD, T_BLACK);
#ifdef DEMO
    draw_text_shadow(x, y + 31, "(C)2026 " VERSION " DEMO", T_LBLUE, T_BLACK);
#else
    draw_text_shadow(x, y + 31, "(C) 2026  " VERSION, T_LBLUE, T_BLACK);
#endif
    if (dev_mode) draw_text_shadow(290, TITLE_LOGO_Y - 18, "DEV", T_ORANGE, T_BLACK);
}

/* vertical menu on the title screen; returns the item, or -1-item for left */
static int menu_left;      /* 0 = centred, else the x of every line */
static void vm_line(const char *t, int y, int on) {
    int w = strlen(t) * 8, x = menu_left ? menu_left : 160 - w / 2;
    fill_rect(0, y - 1, 320, 10, T_NAVY);
    if (on) {
        draw_text_shadow(x - 16, y, ">", T_GOLD, T_BLACK);
        if (!menu_left) draw_text_shadow(x + w + 8, y, "<", T_GOLD, T_BLACK);
    }
    draw_text_shadow(x, y, t, on ? T_GOLD : T_WHITE, T_BLACK);
}
static int vmenu(const char **items, int n, int sel, int y0) {
    int i, k, lh = 10;
    title_clear_menu();
    for (i = 0; i < n; i++) vm_line(items[i], y0 + i * lh, i == sel);
    title_credits();
    flush_input();
    for (;;) {
        int ns = sel, go = 0, left = 0;
        wait_frame();
        k = poll_global();
        if (k == K_RETURN || k == K_SPACE || k == K_ENTER) go = 1;
        if (k == K_ESC && !in_game) return -100;
        if (k == K_D && keydown[K_CTRL] && (keydown[K_LALT] || keydown[K_RALT]) && !in_game) {
            dev_mode ^= 1; sfx(FX_COIN); title_credits(); continue;
        }
        if (joy_tap_y) { ns = (sel + joy_tap_y + n) % n; joy_tap_y = 0; }
        if (joy_tap_x) { if (joy_tap_x < 0) left = 1; go = 1; joy_tap_x = 0; }
        if (mouse_moved)
            for (i = 0; i < n; i++) if (MouseY >= y0 + i * lh - 1 && MouseY < y0 + i * lh + 9) ns = i;
        if (lmb_hit) { lmb_hit = 0; go = 1; }
        if (fire_hit) { fire_hit = 0; go = 1; }
        if (ns != sel) {
            vm_line(items[sel], y0 + sel * lh, 0);
            sel = ns;
            vm_line(items[sel], y0 + sel * lh, 1);
            sfx(FX_CLICK);
        }
        if (go) { sfx(FX_CLICK); return left ? -1 - sel : sel; }
    }
}

static int press_fire(void) {
    int t = 0, k;
    title_clear_menu();
    title_credits();
    flush_input();
    for (;;) {
        wait_frame();
        k = poll_global();
        if (k == K_D && keydown[K_CTRL] && (keydown[K_LALT] || keydown[K_RALT])) { dev_mode ^= 1; sfx(FX_COIN); title_credits(); continue; }
        if ((t & 31) == 0) draw_text_shadow(160 - 9 * 8, MENU_TOP + 44, "PRESS FIRE TO START", T_GOLD, T_BLACK);
        if ((t & 31) == 20) fill_rect(0, MENU_TOP + 44, 320, 10, T_NAVY);
        if ((t & 63) == 0) {
            draw_text_shadow(160 - 13 * 8, MENU_TOP + 70, "1-4 PLAYERS  JOYSTICK / MOUSE", T_LBLUE, T_BLACK);
#ifdef DEMO
            draw_text_shadow(160 - 12 * 4, MENU_TOP + 6, "FREE DEMO VERSION", T_ORANGE, T_BLACK);
#endif
        }
        t++;
        if (fire_hit || lmb_hit || k == K_RETURN || k == K_SPACE) { rnd_seed(FrameCount * 7919 + CUSTOMW(6)); return 1; }
    }
}

static const char *type_name(int t) { return t == PT_HUMAN ? "HUMAN" : t == PT_EASY ? "CPU EASY" : t == PT_NORMAL ? "CPU NORMAL" : "NONE"; }

static int token_used(int tok, int except) {
    int i;
    for (i = 0; i < 4; i++) if (i != except && G.pl[i].type != PT_NONE && G.pl[i].token == tok) return 1;
    return 0;
}

static int setup_players(void) {
    static char lines[10][44];
    const char *items[10];
    int sel = 0, r, i, n;
    for (;;) {
        n = 0;
        for (i = 0; i < 4; i++) {
            sfmt(lines[n], "PLAYER %d: %s", i + 1, type_name(G.pl[i].type)); items[n] = lines[n]; n++;
            sfmt(lines[n], "  TOKEN:  %s", G.pl[i].type == PT_NONE ? "-" : token_names[G.pl[i].token]); items[n] = lines[n]; n++;
        }
        items[n++] = "START THE GAME!";
        items[n++] = "BACK";
        menu_left = 56;
        r = vmenu(items, n, sel, MENU_TOP + 6);
        menu_left = 0;
        if (r == -100) return 0;
        {
            int left = r < 0;
            if (left) r = -1 - r;
            sel = r;
            if (r < 8) {
                int p = r / 2;
                Player *pl = &G.pl[p];
#ifdef DEMO
                if (p >= 2) { sfx(FX_ERROR); continue; }
#endif
                if (!(r & 1)) {
                    int t = pl->type;
                    t = left ? (t + 3) % 4 : (t + 1) % 4;
#ifdef DEMO
                    if (p == 0 && t == PT_NONE) t = left ? PT_NORMAL : PT_HUMAN;
                    if (p == 1 && t == PT_NONE) t = left ? PT_NORMAL : PT_HUMAN;
#endif
                    pl->type = t;
                    if (t != PT_NONE && token_used(pl->token, p)) { int k; for (k = 0; k < 10; k++) if (!token_used(k, p)) { pl->token = k; break; } }
                } else if (pl->type != PT_NONE) {
                    int k, t = pl->token;
                    for (k = 0; k < 10; k++) { t = (t + (left ? 9 : 1)) % 10; if (!token_used(t, p)) break; }
                    pl->token = t;
                }
            } else if (r == 8) {
                int act = 0;
                for (i = 0; i < 4; i++) if (G.pl[i].type != PT_NONE) act++;
                if (act >= 2) return 1;
                sfx(FX_ERROR);
                title_clear_menu();
                draw_text_shadow(160 - 15 * 4, MENU_TOP + 50, "PICK AT LEAST 2 PLAYERS", T_ORANGE, T_BLACK);
                for (i = 0; i < 60; i++) wait_frame();
            } else return 0;
        }
    }
}

static void set_names(void) {
    int i, h = 0, c = 0;
    for (i = 0; i < 4; i++) {
        if (G.pl[i].type == PT_HUMAN) sfmt(player_name[i], "P%d", i + 1), h++;
        else if (G.pl[i].type != PT_NONE) sfmt(player_name[i], "CPU%d", i + 1), c++;
        else player_name[i][0] = 0;
    }
}

void title_menu(void) {
    static char l[8][32];
    const char *items[8];
    int sel = 0, r, n;
    in_game = 0;
    show_title_screen();
    pointer_show(0);
    music_play(0);
    press_fire();
    for (;;) {
        n = 0;
        items[n++] = "START GAME";
#ifndef DEMO
        items[n++] = "LOAD GAME";
#else
        items[n++] = "LOAD GAME (FULL GAME)";
#endif
        sfmt(l[0], "FAST MODE: %s", G.fast ? "ON" : "OFF"); items[n++] = l[0];
        sfmt(l[1], "30 MIN TIMER: %s", G.timer_on ? "ON" : "OFF"); items[n++] = l[1];
        sfmt(l[2], "MUSIC: %s", music_on ? "ON" : "OFF"); items[n++] = l[2];
        sfmt(l[3], "SOUND FX: %s", sfx_on ? "ON" : "OFF"); items[n++] = l[3];
        items[n++] = "QUIT TO WORKBENCH";
        r = vmenu(items, n, sel, MENU_TOP + 18);
        if (r == -100) continue;
        if (r < 0) r = -1 - r;
        sel = r;
        switch (r) {
        case 0:
            if (setup_players()) {
                set_names();
                new_game();
                game_main(0);
                show_title_screen(); pointer_show(0); music_play(0); press_fire();
            }
            break;
        case 1:
#ifndef DEMO
            if (load_game()) {
                set_names();
                game_main(1);
                show_title_screen(); pointer_show(0); music_play(0); press_fire();
            } else {
                title_clear_menu();
                draw_text_shadow(160 - 13 * 4, MENU_TOP + 50, "NO SAVED GAME FOUND", T_ORANGE, T_BLACK);
                { int i; for (i = 0; i < 80; i++) wait_frame(); }
            }
#else
            sfx(FX_ERROR);
#endif
            break;
        case 2:
#ifdef DEMO
            sfx(FX_ERROR);
#else
            G.fast ^= 1;
#endif
            break;
        case 3:
#ifdef DEMO
            sfx(FX_ERROR);
#else
            G.timer_on ^= 1;
#endif
            break;
        case 4: music_on ^= 1; break;
        case 5: sfx_on ^= 1; break;
        case 6: return;
        }
    }
}

/* ---------------- in game: pause + menu (shown on the title picture) ---------------- */
void pause_screen(void) {
    int k;
    paused = 1;
    in_menu = 1;
    show_title_screen();
    title_clear_menu();
    draw_big(160 - 48, MENU_TOP + 30, "PAUSED", T_GOLD, T_BLACK);
    draw_text_shadow(160 - 16 * 4, MENU_TOP + 60, "PRESS P OR FIRE", T_WHITE, T_BLACK);
    title_credits();
    flush_input();
    for (;;) {
        wait_frame();
        k = get_key();
        if (k == K_P || k == K_ESC || k == K_RETURN || fire_hit || lmb_hit) break;
    }
    flush_input();
    show_game_screen();
    in_menu = 0;
    paused = 0;
}

void ingame_menu(void) {
    static char l[3][24];
    const char *items[5];
    int r, sel = 0;
    paused = 1;
    in_menu = 1;
    show_title_screen();
    for (;;) {
        items[0] = "RESUME";
#ifdef DEMO
        items[1] = "SAVE (FULL GAME ONLY)";
#else
        items[1] = can_save ? "SAVE GAME" : "SAVE (AT TURN START)";
#endif
        sfmt(l[0], "MUSIC: %s", music_on ? "ON" : "OFF"); items[2] = l[0];
        sfmt(l[1], "SOUND FX: %s", sfx_on ? "ON" : "OFF"); items[3] = l[1];
        items[4] = "QUIT TO TITLE";
        r = vmenu(items, 5, sel, MENU_TOP + 16);
        if (r == -100) r = 0;
        if (r < 0) r = -1 - r;
        sel = r;
        if (r == 0) break;
        if (r == 1) {
#ifndef DEMO
            if (can_save) {
                int ok = save_game();
                title_clear_menu();
                draw_text_shadow(160 - 11 * 4, MENU_TOP + 50, ok ? "GAME SAVED!" : "SAVE FAILED!", ok ? T_GOLD : T_ORANGE, T_BLACK);
                { int i; for (i = 0; i < 60; i++) wait_frame(); }
                if (ok) break;
            } else sfx(FX_ERROR);
#else
            sfx(FX_ERROR);
#endif
        }
        if (r == 2) music_on ^= 1;
        if (r == 3) sfx_on ^= 1;
        if (r == 4) {
            const char *yn[2] = { "NO, KEEP PLAYING", "YES, QUIT TO TITLE" };
            int q = vmenu(yn, 2, 0, MENU_TOP + 30);
            if (q == 1 || q == -2) {
                in_menu = 0; paused = 0; in_game = 0;
                highlight_square(-1);
                sel_sq = -1;
                longjmp(title_jmp, 1);
            }
        }
    }
    flush_input();
    show_game_screen();
    in_menu = 0;
    paused = 0;
}

/* ---------------- save / load ---------------- */
int save_game(void) {
#ifdef DEMO
    return 0;
#else
    int ok;
    G.magic = SAVE_MAGIC;
    ok = file_save(SAVE_NAME, &G, sizeof G);
    if (surf == &scr_game) {
        if (!in_menu) ui_message(ok ? "GAME SAVED TO DISK." : "SAVE FAILED! IS THE DISK WRITE PROTECTED?", 1);
    }
    return ok;
#endif
}

int load_game(void) {
    static Game tmp;
    long n = file_load(SAVE_NAME, &tmp, sizeof tmp);
    if (n != (long)sizeof tmp || tmp.magic != SAVE_MAGIC) return 0;
    memcpy(&G, &tmp, sizeof G);
    return 1;
}

/* ---------------- start ---------------- */
int amain(void) {
    int i;
    surf = &scr_title;
    if (!sys_takeover()) return 20;
    for (i = 0; i < 4; i++) { G.pl[i].type = i == 0 ? PT_HUMAN : i == 1 ? PT_NORMAL : i == 2 ? PT_EASY : PT_NONE; G.pl[i].token = i; }
#ifdef DEMO
    G.pl[2].type = PT_NONE;
#endif
    G.fast = 0; G.timer_on = 0;
    sprite_set_token(0, -1);
    setjmp(title_jmp);
    in_game = 0; in_menu = 0; paused = 0;
    flush_input();
    title_menu();
    music_stop();
    sys_shutdown();
    return 0;
}
