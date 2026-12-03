/* STRONKIE-OPOLY - the board: all 40 squares from the Stronkie Universe,
   drawing the board, the side panel and the tokens.
   Created By Mark Stronks, Stronkie Soft (c) 2026 */
#include "game.h"
#include "gfx.h"

#define R0 {0,0,0,0,0,0}
const Square board[40] = {
 {SQ_GO, G_NONE, 0, R0, 0, "START", "Stronkie Soft HQ", "START", ""},
 {SQ_PROP, 0, 60, {2,10,30,90,160,250}, 50, "Baseball Dugout", "Stronkie's Baseball", "BALL", "DUG"},
 {SQ_CHEST, G_NONE, 0, R0, 0, "Stronkie Chest", "", "STRK", "CHST"},
 {SQ_PROP, 0, 60, {4,20,60,180,320,450}, 50, "RC Pit Lane", "Stronkie's RC Cup", "RC", "PIT"},
 {SQ_TAX, G_NONE, 200, R0, 0, "Dev Tycoon Tax", "Stronkie Soft Dev Tycoon", "DEV", "TAX"},
 {SQ_STATION, G_STATION, 200, {25,50,100,200,0,0}, 0, "RC Cup Circuit Station", "Stronkie's RC Cup", "RC", "STN"},
 {SQ_PROP, 1, 100, {6,30,90,270,400,550}, 50, "Summer Stadium", "Stronkie's Summer Games", "SUM", "STAD"},
 {SQ_CHANCE, G_NONE, 0, R0, 0, "Chance", "", "", ""},
 {SQ_PROP, 1, 100, {6,30,90,270,400,550}, 50, "Rummy Tiles Cafe", "Stronkie's Rummy Tiles", "RUMY", "CAFE"},
 {SQ_PROP, 1, 120, {8,40,100,300,450,600}, 50, "Tabletop Tavern", "Stronkie's Tabletop Games", "TABL", "TAVN"},
 {SQ_JAIL, G_NONE, 0, R0, 0, "Ghost Trap Jail", "Ghost Zappers", "", ""},
 {SQ_PROP, 2, 140, {10,50,150,450,625,750}, 100, "Ghost Zappers Alley", "Ghost Zappers", "GZ", "ALLY"},
 {SQ_UTIL, G_UTIL, 150, R0, 0, "Ghost Zappers Power Plant", "Ghost Zappers", "GZ", "POWR"},
 {SQ_PROP, 2, 140, {10,50,150,450,625,750}, 100, "Spook City Haunted House", "Ghost Zappers: Spook City", "HAUN", "HSE"},
 {SQ_PROP, 2, 160, {12,60,180,500,700,900}, 100, "Pinball Palace", "Stronkie's Pinball", "PIN", "PAL"},
 {SQ_STATION, G_STATION, 200, {25,50,100,200,0,0}, 0, "Space Trader Shuttle Port", "Stronkie's Space Trader", "SHUT", "PORT"},
 {SQ_PROP, 3, 180, {14,70,200,550,750,950}, 100, "Snake Garden", "Stronkie's Snake", "SNAK", "GRDN"},
 {SQ_CHEST, G_NONE, 0, R0, 0, "Stronkie Chest", "", "STRK", "CHST"},
 {SQ_PROP, 3, 180, {14,70,200,550,750,950}, 100, "Pipe Panic Alley", "Stronkie's Pipe Panic", "PIPE", "ALLY"},
 {SQ_PROP, 3, 200, {16,80,220,600,800,1000}, 100, "Robot Factory", "Stronkie's Robot", "ROBO", "FACT"},
 {SQ_FREE, G_NONE, 0, R0, 0, "Spook City Free Parking", "Ghost Zappers: Spook City", "", ""},
 {SQ_PROP, 4, 220, {18,90,250,700,875,1050}, 150, "Battleship Harbour", "Stronkie's Battleships", "SHIP", "HARB"},
 {SQ_CHANCE, G_NONE, 0, R0, 0, "Chance", "", "", ""},
 {SQ_PROP, 4, 220, {18,90,250,700,875,1050}, 150, "Slot Machine Casino", "Stronkie's Slot Machine", "SLOT", "CASN"},
 {SQ_PROP, 4, 240, {20,100,300,750,925,1100}, 150, "Spook City Tower", "Ghost Zappers: Spook City", "SPK", "TOWR"},
 {SQ_STATION, G_STATION, 200, {25,50,100,200,0,0}, 0, "Time Arcade Express", "Stronkie: Time Arcade", "TIME", "EXP"},
 {SQ_PROP, 5, 260, {22,110,330,800,975,1150}, 150, "Space Trader Station", "Stronkie's Space Trader", "SPCE", "STN"},
 {SQ_PROP, 5, 260, {22,110,330,800,975,1150}, 150, "Dev Tycoon Tower", "Stronkie Soft Dev Tycoon", "DEV", "TOWR"},
 {SQ_UTIL, G_UTIL, 150, R0, 0, "Pipe Panic Water Works", "Stronkie's Pipe Panic", "PIPE", "WATR"},
 {SQ_PROP, 5, 280, {24,120,360,850,1025,1200}, 150, "Time Arcade", "Stronkie: Time Arcade", "TIME", "ARCD"},
 {SQ_GOTOJAIL, G_NONE, 0, R0, 0, "Busted by the Ghost Zappers", "Ghost Zappers", "", ""},
 {SQ_PROP, 6, 300, {26,130,390,900,1100,1275}, 200, "World of Stronkie Castle", "The World of Stronkie", "WOS", "CSTL"},
 {SQ_PROP, 6, 300, {26,130,390,900,1100,1275}, 200, "Summer Games Arena", "Stronkie's Summer Games", "SUM", "ARNA"},
 {SQ_CHEST, G_NONE, 0, R0, 0, "Stronkie Chest", "", "STRK", "CHST"},
 {SQ_PROP, 6, 320, {28,150,450,1000,1200,1400}, 200, "Stronkie Soft HQ", "Stronkie Soft HQ", "SS", "HQ"},
 {SQ_STATION, G_STATION, 200, {25,50,100,200,0,0}, 0, "Battleship Ferry", "Stronkie's Battleships", "SHIP", "FERY"},
 {SQ_CHANCE, G_NONE, 0, R0, 0, "Chance", "", "", ""},
 {SQ_PROP, 7, 350, {35,175,500,1100,1300,1500}, 200, "Stronkie Universe Plaza", "The Stronkie Universe", "UNIV", "PLZA"},
 {SQ_TAX, G_NONE, 100, R0, 0, "Slot Machine Jackpot Tax", "Stronkie's Slot Machine", "LUX", "TAX"},
 {SQ_PROP, 7, 400, {50,200,600,1400,1700,2000}, 200, "Champion's Row", "All Stronkie Soft games", "CHMP", "ROW"},
};
const u8 group_col[10] = { C_BROWN, C_LBLUE, C_PINK, C_ORANGE, C_RED, C_YELLOW, C_GREEN, C_DBLUE, C_BLACK, C_GREY };
const char *const group_name[10] = { "BROWN", "LIGHT BLUE", "PINK", "ORANGE", "RED", "YELLOW", "GREEN", "DARK BLUE", "STATION", "UTILITY" };
const u8 player_col[4] = { C_RED, C_PBLUE, C_GREEN, C_YELLOW };
char player_name[4][10];

void square_rect(int sq, int *x, int *y, int *w, int *h) {
    if (sq == 0) { *x = 214; *y = BY + 214; *w = *h = CORNER; }
    else if (sq < 10) { *x = 214 - CELL * sq; *y = BY + 214; *w = CELL; *h = CORNER; }
    else if (sq == 10) { *x = 0; *y = BY + 214; *w = *h = CORNER; }
    else if (sq < 20) { *x = 0; *y = BY + 214 - CELL * (sq - 10); *w = CORNER; *h = CELL; }
    else if (sq == 20) { *x = 0; *y = BY; *w = *h = CORNER; }
    else if (sq < 30) { *x = CORNER + CELL * (sq - 21); *y = BY; *w = CELL; *h = CORNER; }
    else if (sq == 30) { *x = 214; *y = BY; *w = *h = CORNER; }
    else { *x = 214; *y = BY + CORNER + CELL * (sq - 31); *w = CORNER; *h = CELL; }
}

static int side(int sq) { return sq < 10 ? 0 : sq < 20 ? 1 : sq < 30 ? 2 : 3; }  /* bottom, left, top, right */

static void icon_station(int cx, int cy) {
    fill_rect(cx - 5, cy - 3, 10, 5, C_BLACK);
    fill_rect(cx - 4, cy - 2, 3, 2, C_LBLUE);
    fill_rect(cx + 1, cy - 2, 3, 2, C_LBLUE);
    fill_rect(cx - 6, cy + 3, 12, 1, C_GREY);
    put_pixel(cx - 3, cy + 2, C_WHITE); put_pixel(cx + 2, cy + 2, C_WHITE);
}
static void icon_bolt(int cx, int cy) {
    static const char *b[] = { "...###", "..###.", ".###..", "######", "..###.", ".###..", ".##...", "##...." };
    int r, c;
    for (r = 0; r < 8; r++) for (c = 0; c < 6; c++) if (b[r][c] == '#') put_pixel(cx - 3 + c, cy - 4 + r, C_YELLOW);
    for (r = 0; r < 8; r++) for (c = 0; c < 6; c++) if (b[r][c] == '#' && (c == 5 || b[r][c + 1] != '#')) put_pixel(cx - 2 + c, cy - 4 + r, C_BLACK);
}
static void icon_drop(int cx, int cy) {
    static const char *b[] = { "..#..", "..#..", ".###.", ".###.", "#####", "#####", "#####", ".###." };
    int r, c;
    for (r = 0; r < 8; r++) for (c = 0; c < 5; c++) if (b[r][c] == '#') put_pixel(cx - 2 + c, cy - 4 + r, C_PBLUE);
    put_pixel(cx - 1, cy + 1, C_WHITE);
}
static void icon_chest(int cx, int cy) {
    fill_rect(cx - 6, cy - 3, 12, 8, C_BLACK);
    fill_rect(cx - 5, cy - 2, 10, 3, C_WOOD);
    fill_rect(cx - 5, cy + 1, 10, 3, C_GOLD);
    fill_rect(cx - 1, cy, 2, 3, C_BLACK);
}

void draw_square(int sq) {
    const Square *s = &board[sq];
    int x, y, w, h, sd = side(sq), g = s->group;
    int tx, ty, cx, cy, i;
    char buf[8];
    square_rect(sq, &x, &y, &w, &h);
    fill_rect(x, y, w, h, C_MINT);
    frame_rect(x, y, w, h, C_BLACK);
    cx = x + w / 2; cy = y + h / 2;
    if (s->type == SQ_GO) {
        draw_mini_c(cx, y + 4, "START", C_BLACK);
        draw_text(x + 9, y + 12, "GO", C_RED, -1);
        draw_text(x + 8, y + 12, "GO", C_RED, -1);
        draw_mini_c(cx, y + 24, "+200", C_BLACK);
        fill_rect(x + 5, y + 31, 24, 1, C_RED);
        put_pixel(x + 6, y + 30, C_RED); put_pixel(x + 6, y + 32, C_RED);
        return;
    }
    if (s->type == SQ_JAIL) {
        fill_rect(x + 11, y + 1, 22, 22, C_ORANGE);
        frame_rect(x + 11, y + 1, 22, 22, C_BLACK);
        draw_mini_c(x + 22, y + 4, "GHOST", C_BLACK);
        draw_mini_c(x + 22, y + 10, "TRAP", C_BLACK);
        for (i = 0; i < 4; i++) fill_rect(x + 14 + i * 5, y + 16, 1, 7, C_BLACK);
        draw_mini(x + 3, y + 26, "VISIT", C_BLACK);
        draw_mini(x + 2, y + 5, "J", C_BLACK); draw_mini(x + 2, y + 11, "U", C_BLACK);
        draw_mini(x + 2, y + 17, "S", C_BLACK);
        return;
    }
    if (s->type == SQ_FREE) {
        draw_mini_c(cx, y + 3, "FREE", C_BLACK);
        fill_rect(cx - 6, y + 10, 12, 12, C_PBLUE);
        frame_rect(cx - 6, y + 10, 12, 12, C_BLACK);
        draw_char(cx - 3, y + 12, 'P', C_WHITE, -1);
        draw_mini_c(cx, y + 25, "PARK", C_BLACK);
        return;
    }
    if (s->type == SQ_GOTOJAIL) {
        draw_mini_c(cx, y + 3, "BUSTED", C_RED);
        draw_token_icon(cx - 6, y + 10, 3, C_WHITE);
        draw_mini_c(cx, y + 26, "TO JAIL", C_BLACK);
        return;
    }
    /* colour band on the inner side */
    if (s->type == SQ_PROP) {
        int c = group_col[g];
        if (sd == 0) fill_rect(x + 1, y + 1, w - 2, 7, c), fill_rect(x + 1, y + 8, w - 2, 1, C_BLACK);
        else if (sd == 1) fill_rect(x + w - 8, y + 1, 7, h - 2, c), fill_rect(x + w - 9, y + 1, 1, h - 2, C_BLACK);
        else if (sd == 2) fill_rect(x + 1, y + h - 8, w - 2, 7, c), fill_rect(x + 1, y + h - 9, w - 2, 1, C_BLACK);
        else fill_rect(x + 1, y + 1, 7, h - 2, c), fill_rect(x + 8, y + 1, 1, h - 2, C_BLACK);
    }
    /* text area */
    if (sd == 0) { tx = cx; ty = y + 10; }
    else if (sd == 2) { tx = cx; ty = y + 3; }
    else if (sd == 1) { tx = x + 13; ty = y + 2; }
    else { tx = x + 21; ty = y + 2; }
    buf[0] = 0;
    if (s->type == SQ_PROP || s->type == SQ_STATION || s->type == SQ_UTIL || s->type == SQ_TAX)
        sfmt(buf, "%d", s->price);
    if (s->type == SQ_CHANCE) {
        int c = sq == 7 ? C_PBLUE : sq == 22 ? C_RED : C_ORANGE;
        if (sd == 0 || sd == 2) {
            draw_text(cx - 3, cy - 6, "?", C_BLACK, -1);
            draw_text(cx - 4, cy - 7, "?", c, -1);
            draw_mini_c(cx, sd == 0 ? y + 26 : y + 3, "CHNC", C_BLACK);
        } else {
            draw_text(cx - 3, cy - 3, "?", C_BLACK, -1);
            draw_text(cx - 4, cy - 4, "?", c, -1);
        }
        return;
    }
    if (s->type == SQ_CHEST) {
        if (sd == 0 || sd == 2) {
            icon_chest(cx, cy);
            draw_mini_c(cx, sd == 0 ? y + 26 : y + 3, "CHST", C_BLACK);
        } else { icon_chest(cx, cy - 1); }
        return;
    }
    if (sd == 0 || sd == 2) {
        draw_mini_c(tx, ty, s->l1, C_BLACK);
        draw_mini_c(tx, ty + 6, s->l2, C_BLACK);
        if (s->type == SQ_STATION) icon_station(cx, ty + 15);
        else if (s->type == SQ_UTIL) { if (sq == 12) icon_bolt(cx, ty + 15); else icon_drop(cx, ty + 15); }
        draw_mini_c(tx, sd == 0 ? y + 25 : y + 21, buf, C_BLACK);
    } else {
        draw_mini_c(tx, ty, s->l1, C_BLACK);
        draw_mini_c(tx, ty + 6, s->l2, C_BLACK);
        draw_mini_c(tx, ty + 12, buf, C_BLACK);
        if (s->type == SQ_STATION) icon_station(sd == 1 ? x + 27 : x + 6, cy);
        else if (s->type == SQ_UTIL) { if (sq == 12) icon_bolt(x + 28, cy); else icon_drop(x + 6, cy); }
    }
    /* owner, houses */
    if (G.owner[sq] >= 0) {
        int pc = player_col[G.owner[sq]], mx, my, mw, mh;
        if (sd == 0) { mx = cx - 4; my = y + h - 4; mw = 8; mh = 3; }
        else if (sd == 2) { mx = cx - 4; my = y + 1; mw = 8; mh = 3; }
        else if (sd == 1) { mx = x + 1; my = cy - 4; mw = 3; mh = 8; }
        else { mx = x + w - 4; my = cy - 4; mw = 3; mh = 8; }
        fill_rect(mx - 1, my - 1, mw + 2, mh + 2, C_BLACK);
        fill_rect(mx, my, mw, mh, G.mortg[sq] ? C_GREY : pc);
        if (G.mortg[sq]) { put_pixel(mx + mw / 2, my + mh / 2, pc); }
        if (s->type == SQ_PROP && G.houses[sq]) {
            int n = G.houses[sq];
            if (n == 5) {
                if (sd == 0 || sd == 2) { int yy = sd == 0 ? y + 2 : y + h - 7; fill_rect(cx - 6, yy, 12, 5, C_BLACK); fill_rect(cx - 5, yy + 1, 10, 3, C_GREEN); }
                else { int xx = sd == 1 ? x + w - 7 : x + 2; fill_rect(xx, cy - 6, 5, 12, C_BLACK); fill_rect(xx + 1, cy - 5, 3, 10, C_GREEN); }
            } else for (i = 0; i < n; i++) {
                if (sd == 0 || sd == 2) { int yy = sd == 0 ? y + 2 : y + h - 7; fill_rect(x + 1 + i * 5 - (i > 1), yy, 5, 5, C_BLACK); fill_rect(x + 2 + i * 5 - (i > 1), yy + 1, 3, 3, C_RED); }
                else { int xx = sd == 1 ? x + w - 7 : x + 2; fill_rect(xx, y + 1 + i * 5 - (i > 1), 5, 5, C_BLACK); fill_rect(xx + 1, y + 2 + i * 5 - (i > 1), 3, 3, C_RED); }
            }
        }
    }
}

void draw_board(void) {
    int i;
    fill_rect(0, 0, 256, 256, C_WOOD);
    fill_rect(CORNER - 1, BY + CORNER - 1, CWID + 2, CWID + 2, C_BLACK);
    for (i = 0; i < 40; i++) draw_square(i);
    centre_clear();
}

/* ---------------- side panel ---------------- */
void draw_player_box(int p) {
    int y = BY + p * 54, x = PANEL_X;
    Player *pl = &G.pl[p];
    char b[16];
    fill_rect(x, y, 64, 52, C_SLATE);
    if (pl->type == PT_NONE) { frame_rect(x, y, 64, 52, C_BLACK); return; }
    frame_rect(x, y, 64, 52, p == G.cur && in_game ? C_GOLD : C_BLACK);
    if (p == G.cur && in_game) frame_rect(x + 1, y + 1, 62, 50, C_GOLD);
    fill_rect(x + 3, y + 3, 18, 16, player_col[p]);
    fill_rect(x + 4, y + 4, 16, 14, C_SLATE);
    draw_token_icon(x + 5, y + 4, pl->token, player_col[p]);
    draw_text(x + 24, y + 3, player_name[p], C_WHITE, -1);
    draw_mini(x + 24, y + 13, pl->type == PT_HUMAN ? "HUMAN" : pl->type == PT_EASY ? "CPU EASY" : "CPU NORM", C_GREY);
    if (pl->bankrupt) { draw_text(x + 4, y + 26, "BUST!", C_RED, -1); return; }
    sfmt(b, "%l", pl->money);
    fill_rect(x + 4, y + 23, 9, 9, C_GOLD);
    frame_rect(x + 4, y + 23, 9, 9, C_BLACK);
    draw_mini(x + 7, y + 25, "S", C_BLACK);
    draw_text(x + 16, y + 24, b, pl->money < 0 ? C_RED : C_WHITE, -1);
    sfmt(b, "PROPS %d", count_owned(p));
    draw_mini(x + 4, y + 36, b, C_WHITE);
    if (pl->in_jail) draw_mini(x + 4, y + 43, "IN JAIL", C_ORANGE);
    else if (pl->skip_turn) draw_mini(x + 4, y + 43, "SKIP TURN", C_ORANGE);
    if (pl->jail_cards) { sfmt(b, "FREE x%d", pl->jail_cards); draw_mini(x + 32, y + 43, b, C_GOLD); }
}

void draw_timer(void) {
    char b[16];
    int x = PANEL_X, y = BY + 216;
    fill_rect(x, y, 64, 32, C_SLATE);
    frame_rect(x, y, 64, 32, C_BLACK);
    sfmt(b, "ROUND %d", G.round);
    draw_mini(x + 4, y + 4, b, C_WHITE);
    if (G.timer_on) {
        long s = G.timer_frames / 50;
        if (s < 0) s = 0;
        sfmt(b, "%d:%c%c", (int)(s / 60), '0' + (int)(s % 60) / 10, '0' + (int)(s % 60) % 10);
        draw_text(x + 4, y + 12, b, s < 120 ? C_RED : C_GOLD, -1);
    } else if (G.fast) draw_mini(x + 4, y + 14, "FAST MODE", C_GOLD);
    if (dev_mode) draw_mini(x + 44, y + 25, "DEV", C_RED);
#ifdef DEMO
    draw_mini(x + 4, y + 25, "DEMO", C_ORANGE);
#endif
}

void draw_panel(void) {
    int p;
    for (p = 0; p < 4; p++) draw_player_box(p);
    draw_timer();
}

/* ---------------- tokens (sprites) ---------------- */
static const u8 tok_spr[4] = { 2, 4, 6, 1 };
int token_sprite(int p) { return tok_spr[p]; }
void token_place(int p, int sq) {
    int x, y, w, h, ox, oy;
    square_rect(sq, &x, &y, &w, &h);
    if (sq == 10 && G.pl[p].in_jail) { x += 11; w = 22; h = 22; }
    else if (sq == 10) { w = 11; }
    ox = (p & 1) ? 1 : -1;
    oy = (p & 2) ? 1 : -1;
    if (w < 16) ox = 0;
    sprite_pos(tok_spr[p], x + w / 2 - 6 + ox * (w >= 30 ? 7 : 4), y + h / 2 - 6 + oy * (h >= 30 ? 7 : 4));
}
void token_hide(int p) { sprite_pos(tok_spr[p], 0, -100); }
void token_place_all(void) {
    int p;
    for (p = 0; p < 4; p++) {
        if (G.pl[p].type == PT_NONE || G.pl[p].bankrupt) token_hide(p);
        else { sprite_set_token(tok_spr[p], G.pl[p].token); token_place(p, G.pl[p].pos); }
    }
}
