/* Stronkie's Opoly - the centre of the board: messages, buttons, property
   cards, dice, the manage screen (build / sell / mortgage) and trading.
   Joystick: move between buttons, fire = press. Mouse: point and click
   (also on the board squares). Keys: cursor keys, Return/Space, 1-9.
   Created By Mark Stronks, Stronkie Soft (c) 2026 */
#include "game.h"
#include "gfx.h"
#include "sound.h"
#include "boardgfx.h"
#include "v3gfx.h"

int sel_sq = -1;
#define HEAD_Y (CY0 + 4)
#define BODY_Y (CY0 + 20)
#define BTN_BOTTOM (CY0 + popup_h - 4)

extern int poll_global(void);
extern void dev_key(int k);

static int next_popup = CHT;
void ui_next_popup(int h) { next_popup = h; }
void centre_clear(void) { popup_open(next_popup); next_popup = CHT; }
void centre_logo(int y) {
    fill_rect(CX0 + 70, y - 2, LOGO_W + 4, LOGO_H + 4, C_BLACK);
    copy_img(logo_img, LOGO_W, LOGO_H, 0, 0, 80, y, LOGO_W, LOGO_H);
}
void dice_draw(int a, int b) {
    die_at(272, HEAD_Y - 1, a, 0);
    die_at(288, HEAD_Y - 1, b, 0);
}

/* top line: whose turn + the dice */
static void centre_head(void) {
    int p = G.cur;
    char b[24];
    centre_clear();
    if (!in_game) return;
    bevel(CX0 + 4, HEAD_Y - 1, CWID - 48, 13, C_SLATE, 3, C_DSLATE);
    fill_rect(CX0 + 6, HEAD_Y + 1, 9, 9, C_BLACK); fill_rect(CX0 + 7, HEAD_Y + 2, 7, 7, player_col[p]);
    sfmt(b, "%s'S TURN", player_name[p]);
    draw_text_shadow(CX0 + 20, HEAD_Y + 2, b, C_WHITE, C_BLACK);
    dice_draw(G.dice[0], G.dice[1]);
}

void ui_head(void) { centre_head(); }

void centre_idle(void) { popup_close(); camera_render(); }

/* word wrap, centred, 21 columns, 9 pixel lines; returns the next y */
int wrap_cols = 36, wrap_cx = CX0 + CWID / 2;
static int wrap(int y, const char *s, int col, int maxlines, int draw) {
    char line[40];
    int n = 0;
    while (*s && n < maxlines) {
        int len = 0, brk = -1;
        while (s[len] && s[len] != '\n' && len < wrap_cols) { if (s[len] == ' ') brk = len; len++; }
        if (s[len] && s[len] != '\n' && s[len] != ' ' && brk > 0) len = brk;
        memcpy(line, s, len); line[len] = 0;
        str_upper(line);
        if (draw) draw_text_c(wrap_cx, y, line, col, -1);
        y += 9; n++;
        s += len;
        while (*s == ' ') s++;
        if (*s == '\n') s++;
    }
    return y;
}
void ui_wrap(int y, const char *s, int col, int maxlines) { wrap(y, s, col, maxlines, 1); }

/* ---------------- buttons ---------------- */
void ui_layout(Button *b, int n, int y) {
    int i, rows = 1, rw = 0, start = 0, gap = 3, maxw = CWID - 10;
    int ws[12];
    for (i = 0; i < n; i++) { ws[i] = strlen(b[i].label) * 8 + 8; if (ws[i] < 26) ws[i] = 26; }
    /* count rows */
    for (i = 0; i < n; i++) { if (rw + ws[i] > maxw && rw) { rows++; rw = 0; } rw += ws[i] + gap; }
    if (y < 0) y = BTN_BOTTOM - rows * 19 + 3;
    rw = 0; start = 0;
    for (i = 0; i <= n; i++) {
        if (i == n || (rw + ws[i] > maxw && rw)) {
            int x = CX0 + (CWID - (rw - gap)) / 2, k;
            for (k = start; k < i; k++) { b[k].x = x; b[k].y = y; b[k].w = ws[k]; b[k].h = 16; x += ws[k] + gap; }
            y += 19; rw = 0; start = i;
            if (i == n) break;
        }
        rw += ws[i] + gap;
    }
}

static void btn_draw(Button *b, int focus) { draw_button(b->x, b->y, b->w, b->h, b->label, !b->on ? 0 : focus ? 2 : 1); }

static int point_sq(int x, int y) { return camera_hit(x, y); }

int ui_run(Button *b, int n, int flags, int focus) {
    int i, k;
    if (focus < 0 || focus >= n || !b[focus].on) { focus = 0; while (focus < n - 1 && !b[focus].on) focus++; }
    for (i = 0; i < n; i++) btn_draw(&b[i], i == focus);
    pointer_show(1);
    flush_input();
    for (;;) {
        int nf = focus, press = 0;
        wait_frame();
        k = poll_global();
        if (k == K_RETURN || k == K_SPACE || k == K_ENTER) press = 1;
        else if (k >= 1 && k <= 9 && k - 1 < n && b[k - 1].on) { nf = k - 1; press = 1; }
        else if (k >= K_F1 && k <= K_F4 && dev_mode && in_game) { dev_key(k); for (i = 0; i < n; i++) btn_draw(&b[i], i == focus); }
        if (joy_tap_x || joy_tap_y) {
            int d = joy_tap_x ? joy_tap_x : joy_tap_y, t;
            for (t = 0; t < n; t++) { nf = (nf + d + n) % n; if (b[nf].on) break; }
            joy_tap_x = joy_tap_y = 0;
            sfx(FX_CLICK);
        }
        if (mouse_moved) {
            for (i = 0; i < n; i++) if (b[i].on && MouseX >= b[i].x && MouseX < b[i].x + b[i].w && MouseY >= b[i].y && MouseY < b[i].y + b[i].h) nf = i;
        }
        if (lmb_hit) {
            lmb_hit = 0;
            for (i = 0; i < n; i++) if (b[i].on && MouseX >= b[i].x && MouseX < b[i].x + b[i].w && MouseY >= b[i].y && MouseY < b[i].y + b[i].h) { nf = i; press = 1; }
            if (!press && (flags & UI_BOARD)) {
                int sq = point_sq(MouseX, MouseY);
                if (sq >= 0) { sfx(FX_CLICK); return 100 + sq; }
            }
        }
        if (fire_hit) { fire_hit = 0; press = 1; }
        if (nf != focus) { btn_draw(&b[focus], 0); focus = nf; btn_draw(&b[focus], 1); }
        if (press && b[focus].on) { sfx(FX_CLICK); return b[focus].id; }
    }
}

int any_human(void) {
    int p;
    for (p = 0; p < 4; p++) if (G.pl[p].type == PT_HUMAN && !G.pl[p].bankrupt) return 1;
    return 0;
}

/* AI pacing: wait (fire / mouse button / key skips) */
void ai_wait(int frames) {
    flush_input();
    while (frames-- > 0) {
        int k;
        wait_frame();
        k = poll_global();
        if (fire_hit || lmb_hit || k == K_SPACE || k == K_RETURN) { fire_hit = lmb_hit = 0; frames = frames > 4 ? 4 : frames; }
    }
}

int ui_message(const char *s, int human) {
    Button ok = { 0, 0, 0, 0, "OK", 0, 1 };
    if (!*s) return 0;
    ticker(s);
    if (!human) { popup_close(); ai_wait(any_human() ? 55 : 30); return 0; }
    centre_head();
    wrap(BODY_Y + 8, s, C_BLACK, 5, 1);
    ui_layout(&ok, 1, -1); ui_run(&ok, 1, 0, 0);
    popup_close();
    return 0;
}

int ui_ask(const char *s, const char *a, const char *bl) {
    Button b[2] = { { 0, 0, 0, 0, 0, 0, 1 }, { 0, 0, 0, 0, 0, 1, 1 } };
    b[0].label = a; b[1].label = bl;
    centre_head();
    wrap(BODY_Y + 8, s, C_BLACK, 5, 1);
    ui_layout(b, 2, -1);
    return ui_run(b, 2, 0, 0);
}

/* the property card: its picture, name band and the rents, in the popup */
void show_card(int sq, int owner_line) {
    const Square *s = &board[sq];
    char b[40], name[40];
    int band = s->type == SQ_PROP ? group_col[s->group] : C_SLATE, i;
    int fg = (band == C_YELLOW || band == C_LBLUE || band == C_PINK || band == C_ORANGE) ? C_BLACK : C_WHITE;
    int x = CX0 + 80, y = BODY_Y;
    /* name band over the header */
    fill_rect(CX0 + 4, HEAD_Y - 1, CWID - 52, 13, C_BLACK);
    fill_rect(CX0 + 5, HEAD_Y, CWID - 54, 11, band);
    memcpy(name, s->name, strlen(s->name) + 1);
    str_upper(name);
    draw_text_c(CX0 + 4 + (CWID - 52) / 2, HEAD_Y + 2, name, fg, -1);
    /* picture */
    fill_rect(CX0 + 7, y + 1, PIC_W + 2, PIC_H + 2, C_BLACK);
    copy_img(pic_img + (long)sq * PIC_BYTES, PIC_W, PIC_H, 0, 0, CX0 + 8, y, PIC_W, PIC_H);
    memcpy(name, s->game, strlen(s->game) + 1);
    str_upper(name);
    if (s->type == SQ_PROP) {
        static const char *const lab[8] = { "RENT", "1 HOUSE", "2 HOUSES", "3 HOUSES", "4 HOUSES", "HOTEL", "HOUSE", "MORTG." };
        for (i = 0; i < 8; i++) {
            int cx = x + (i / 4) * 108, cy = y + (i % 4) * 10, v = i < 6 ? s->rent[i] : i == 6 ? s->hcost : s->price / 2;
            if (G.houses[sq] == i && i < 6 && G.owner[sq] >= 0) fill_rect(cx - 2, cy - 1, 104, 10, C_PYEL);
            draw_text(cx, cy, lab[i], C_BLACK, -1);
            sfmt(b, "%d", v);
            draw_text(cx + 100 - strlen(b) * 8, cy, b, C_DKBR, -1);
        }
    } else if (s->type == SQ_STATION) {
        static const short st[4] = { 25, 50, 100, 200 };
        for (i = 0; i < 4; i++) { sfmt(b, "%d STATION%s", i + 1, i ? "S" : ""); draw_text(x, y + i * 10, b, C_BLACK, -1); sfmt(b, "%d", st[i]); draw_text(x + 100 - strlen(b) * 8, y + i * 10, b, C_DKBR, -1); }
        sfmt(b, "%d", s->price / 2); draw_text(x + 108, y, "MORTG.", C_BLACK, -1); draw_text(x + 208 - strlen(b) * 8, y, b, C_DKBR, -1);
    } else if (s->type == SQ_UTIL) {
        draw_text(x, y, "1 OWNED: DICE x4", C_BLACK, -1);
        draw_text(x, y + 10, "2 OWNED: DICE x10", C_BLACK, -1);
        sfmt(b, "MORTGAGE %d", s->price / 2); draw_text(x, y + 20, b, C_BLACK, -1);
    } else {
        ui_wrap(y + 10, name, C_BLACK, 2);
    }
    if (s->type == SQ_PROP || s->type == SQ_STATION || s->type == SQ_UTIL) {
        draw_mini(x, y + 42, name, C_GREY);
        if (owner_line) {
            int o = G.owner[sq];
            if (o < 0) sfmt(b, "FOR SALE: %d", s->price);
            else if (G.mortg[sq]) sfmt(b, "MORTG: %s", player_name[o]);
            else sfmt(b, "OWNER %s", player_name[o]);
            draw_text(x + 104, y + 40, b, o < 0 ? C_DBLUE : player_col[o] == C_YELLOW ? C_WOOD : player_col[o], -1);
        }
    }
}

void highlight_square(int sq) {
    sel_sq = sq;
    if (sq >= 0) camera_goto(sq, 1); else camera_render();
}

/* ---------------- manage: build / sell / mortgage ---------------- */
static int next_owned(int p, int from, int dir) {
    int i, s = from;
    for (i = 0; i < 40; i++) {
        s = (s + dir + 40) % 40;
        if (G.owner[s] == p) return s;
    }
    return -1;
}

void manage_screen(int p, long owe) {
    Button b[8] = {
        { 0, 0, 0, 0, "<", 0, 1 }, { 0, 0, 0, 0, ">", 1, 1 }, { 0, 0, 0, 0, "BUILD", 2, 1 }, { 0, 0, 0, 0, "SELL", 3, 1 },
        { 0, 0, 0, 0, "MORT", 4, 1 }, { 0, 0, 0, 0, "REPAY", 5, 1 }, { 0, 0, 0, 0, "DONE", 6, 1 }, { 0, 0, 0, 0, "BUST", 7, 1 } };
    int nb = owe ? 8 : 7, sq = next_owned(p, G.pl[p].pos, 1), focus = 1, r;
    char t[40];
    if (owe) { b[6].label = "PAY"; b[2].label = "-"; b[5].label = "-"; }
    for (;;) {
        highlight_square(sq);
        centre_head();
        if (sq < 0) {
            wrap(BODY_Y + 10, "YOU HAVE NO PROPERTIES YET.", C_BLACK, 3, 1);
        } else show_card(sq, 1);
        if (owe) { sfmt(t, "OWE %l  CASH %l", owe, G.pl[p].money); ticker(t); }
        b[0].on = b[1].on = sq >= 0;
        b[2].on = sq >= 0 && can_build(p, sq) && !owe;
        b[3].on = sq >= 0 && can_sell(p, sq);
        b[4].on = sq >= 0 && can_mortgage(p, sq);
        b[5].on = sq >= 0 && can_unmortgage(p, sq) && !owe;
        b[6].on = !owe || G.pl[p].money >= owe;
        b[7].on = owe && G.pl[p].money + liquid_value(p) < owe;
        ui_layout(b, nb, -1);
        r = ui_run(b, nb, UI_BOARD, focus);
        if (r >= 100) { if (G.owner[r - 100] == p) sq = r - 100; else sfx(FX_ERROR); continue; }
        focus = r;
        switch (r) {
        case 0: sq = next_owned(p, sq, -1); break;
        case 1: sq = next_owned(p, sq, 1); break;
        case 2: do_build(sq); sfx(FX_BUILD); break;
        case 3: do_sell(sq); sfx(FX_COIN); break;
        case 4: do_mortgage(sq); sfx(FX_COIN); break;
        case 5: do_unmortgage(sq); sfx(FX_PAY); break;
        case 6: case 7: highlight_square(-1); popup_close(); draw_player_box(p); return;
        }
        draw_player_box(p);
    }
}

/* ---------------- trading ---------------- */
extern const s8 own_idx[40];
extern const u8 own_sq[28];
static int tradable(int sq, int a, int b) {
    int o = G.owner[sq];
    if (own_idx[sq] < 0 || (o != a && o != b)) return 0;
    if (board[sq].type == SQ_PROP && group_has_houses(board[sq].group)) return 0;
    return 1;
}
static void list_props(char *d, u32 mask) {
    int i, n = 0;
    *d = 0;
    for (i = 0; i < 28; i++) if (mask & (1UL << i)) {
        const Square *s = &board[own_sq[i]];
        if (n++) *d++ = ',';
        { const char *q = s->l1; while (*q) *d++ = *q++; }
        { const char *q = s->l2; while (*q) *d++ = *q++; }
    }
    if (!n) { const char *q = "NOTHING"; while (*q) *d++ = *q++; }
    *d = 0;
}

void trade_summary(int y, int a, int b, u32 give, u32 get, long money) {
    char buf[200], t[40];
    int lx = CX0 + CWID / 4 + 2, rx = CX0 + CWID * 3 / 4 - 2;
    fill_rect(CX0 + CWID / 2, y, 1, 28, C_MSHADE);
    sfmt(t, "%s GIVES", player_name[a]);
    draw_text_c(lx, y, t, player_col[a] == C_YELLOW ? C_WOOD : player_col[a], -1);
    sfmt(t, "%s GIVES", player_name[b]);
    draw_text_c(rx, y, t, player_col[b] == C_YELLOW ? C_WOOD : player_col[b], -1);
    wrap_cols = 17;
    wrap_cx = lx; list_props(buf, give); wrap(y + 10, buf, C_BLACK, 2, 1);
    wrap_cx = rx; list_props(buf, get); wrap(y + 10, buf, C_BLACK, 2, 1);
    wrap_cols = 36; wrap_cx = CX0 + CWID / 2;
    if (money > 0) sfmt(t, "+ %s PAYS %l", player_name[a], money);
    else if (money < 0) sfmt(t, "+ %s PAYS %l", player_name[b], -money);
    else t[0] = 0;
    draw_text_c(CX0 + CWID / 2, y + 30, t, C_DBLUE, -1);
}

static void do_trade(int a, int b, u32 give, u32 get, long money) {
    int i;
    for (i = 0; i < 28; i++) {
        if (give & (1UL << i)) G.owner[own_sq[i]] = b;
        if (get & (1UL << i)) G.owner[own_sq[i]] = a;
    }
    G.pl[a].money -= money;
    G.pl[b].money += money;
    if (money) coin_fly(money > 0 ? a : b, money > 0 ? b : a);
    camera_render();
    draw_player_box(a); draw_player_box(b);
}

int trade_offer_to(int from, int to, u32 give, u32 get, long money) {
    int ok;
    char t[48];
    if (G.pl[to].type == PT_HUMAN) {
        Button b[2] = { { 0, 0, 0, 0, "ACCEPT", 0, 1 }, { 0, 0, 0, 0, "DECLINE", 1, 1 } };
        centre_head();
        sfmt(t, "%s: TRADE OFFER", player_name[to]);
        draw_text_c(CX0 + CWID / 2, BODY_Y, t, C_BLACK, -1);
        trade_summary(BODY_Y + 10, from, to, give, get, money);
        ui_layout(b, 2, -1);
        ok = ui_run(b, 2, 0, 1) == 0;
    } else {
        centre_head();
        sfmt(t, "%s THINKS...", player_name[to]);
        draw_text_c(CX0 + CWID / 2, BODY_Y + 20, t, C_BLACK, -1);
        ai_wait(40);
        ok = ai_accept_trade(to, from, give, get, money);
    }
    if (ok) { do_trade(from, to, give, get, money); sfx(FX_BUY); }
    else sfx(FX_ERROR);
    sfmt(t, "%s %s THE TRADE.", player_name[to], ok ? "ACCEPTS" : "DECLINES");
    ui_message(t, G.pl[from].type == PT_HUMAN);
    return ok;
}

void trade_screen(int p) {
    Button pb[4], b[7] = {
        { 0, 0, 0, 0, "<", 0, 1 }, { 0, 0, 0, 0, ">", 1, 1 }, { 0, 0, 0, 0, "PICK", 2, 1 },
        { 0, 0, 0, 0, "+50", 3, 1 }, { 0, 0, 0, 0, "-50", 4, 1 }, { 0, 0, 0, 0, "OFFER", 5, 1 }, { 0, 0, 0, 0, "CANCEL", 6, 1 } };
    int n = 0, i, partner, r, cur = -1, focus = 1;
    u32 give = 0, get = 0;
    long money = 0;
    char t[48];
    for (i = 0; i < 4; i++) if (i != p && G.pl[i].type != PT_NONE && !G.pl[i].bankrupt) {
        pb[n].label = player_name[i]; pb[n].id = i; pb[n].on = 1; n++;
    }
    pb[n].label = "CANCEL"; pb[n].id = -1; pb[n].on = 1; n++;
    centre_head();
    wrap(BODY_Y + 10, "TRADE WITH WHO?", C_BLACK, 2, 1);
    ui_layout(pb, n, -1);
    partner = ui_run(pb, n, 0, 0);
    if (partner < 0) return;
    for (i = 0; i < 40; i++) if (tradable(i, p, partner)) { cur = i; break; }
    for (;;) {
        highlight_square(cur);
        centre_head();
        if (cur >= 0) {
            char nm[32];
            memcpy(nm, board[cur].name, strlen(board[cur].name) + 1);
            str_upper(nm);
            if (strlen(nm) > 21) nm[21] = 0;
            draw_text_c(CX0 + CWID / 2, BODY_Y, nm, ((own_idx[cur] >= 0 && (((give | get) >> own_idx[cur]) & 1))) ? C_RED : C_DBLUE, -1);
        } else draw_text_c(CX0 + CWID / 2, BODY_Y, "NOTHING TO TRADE", C_BLACK, -1);
        trade_summary(BODY_Y + 10, p, partner, give, get, money);
        b[0].on = b[1].on = b[2].on = cur >= 0;
        b[5].on = (give || get || money) && (money <= 0 || G.pl[p].money >= money) && (money >= 0 || G.pl[partner].money >= -money);
        ui_layout(b, 7, -1);
        r = ui_run(b, 7, UI_BOARD, focus);
        if (r >= 100) {
            if (tradable(r - 100, p, partner)) { cur = r - 100; r = 2; } else { sfx(FX_ERROR); continue; }
        } else focus = r;
        if (r == 0 || r == 1) {
            int s = cur;
            for (i = 0; i < 40; i++) { s = (s + (r ? 1 : -1) + 40) % 40; if (tradable(s, p, partner)) { cur = s; break; } }
        } else if (r == 2 && cur >= 0) {
            u32 m = 1UL << own_idx[cur];
            if (G.owner[cur] == p) give ^= m; else get ^= m;
        } else if (r == 3) money += 50;
        else if (r == 4) money -= 50;
        else if (r == 5) { highlight_square(-1); trade_offer_to(p, partner, give, get, money); popup_close(); return; }
        else if (r == 6) { highlight_square(-1); popup_close(); return; }
        sfmt(t, "");
    }
}
