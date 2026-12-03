/* STRONKIE-OPOLY - the board: all 40 squares from the Stronkie Universe,
   drawing the board, the side panel and the tokens.
   Created By Mark Stronks, Stronkie Soft (c) 2026 */
#include "game.h"
#include "gfx.h"
#include "boardgfx.h"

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

static void house(int x, int y) {          /* 5x6 red house with a roof */
    fill_rect(x + 1, y + 2, 5, 4, 0);
    fill_rect(x + 2, y + 3, 3, 2, 23);
    put_pixel(x + 3, y, 0); fill_rect(x + 2, y + 1, 3, 1, 0); fill_rect(x + 1, y + 2, 5, 1, 21);
    put_pixel(x + 3, y + 1, 21);
}
static void hotel(int x, int y, int vert) {
    if (!vert) { fill_rect(x, y, 13, 6, 0); fill_rect(x + 1, y + 1, 11, 4, 10); fill_rect(x + 1, y + 1, 11, 1, 30); put_pixel(x + 3, y + 3, 18); put_pixel(x + 6, y + 3, 18); put_pixel(x + 9, y + 3, 18); }
    else { fill_rect(x, y, 6, 13, 0); fill_rect(x + 1, y + 1, 4, 11, 10); fill_rect(x + 1, y + 1, 1, 11, 30); put_pixel(x + 3, y + 3, 18); put_pixel(x + 3, y + 6, 18); put_pixel(x + 3, y + 9, 18); }
}

void draw_square(int sq) {
    const Square *s = &board[sq];
    int x, y, w, h, sd = side(sq), cx, cy, i;
    square_rect(sq, &x, &y, &w, &h);
    copy_img(board_img, 256, 256, x, y, x, y, w, h);
    cx = x + w / 2; cy = y + h / 2;
    if (G.owner[sq] >= 0) {
        int pc = player_col[G.owner[sq]], mx, my;
        /* owner: a little coin in the player colour on the outer edge */
        if (sd == 0) { mx = cx - 3; my = y + h - 6; }
        else if (sd == 2) { mx = cx - 3; my = y + 1; }
        else if (sd == 1) { mx = x + 1; my = y; }
        else { mx = x + w - 7; my = y; }
        if (sd == 1 || sd == 3) { fill_rect(mx, my + 1, 6, 5, 0); fill_rect(mx + 1, my + 2, 4, 3, G.mortg[sq] ? 3 : pc); }
        else { fill_rect(mx + 1, my, 4, 6, 0); fill_rect(mx, my + 1, 6, 4, 0); fill_rect(mx + 1, my + 1, 4, 4, G.mortg[sq] ? 3 : pc); }
        put_pixel(mx + 2, my + 1, G.mortg[sq] ? 1 : 18);
        if (G.mortg[sq]) { put_pixel(mx + 2, my + 3, 0); put_pixel(mx + 3, my + 2, 0); }
        if (s->type == SQ_PROP && G.houses[sq]) {
            int n = G.houses[sq];
            if (n == 5) {
                if (sd == 0) hotel(cx - 6, y + 1, 0);
                else if (sd == 2) hotel(cx - 6, y + h - 7, 0);
                else if (sd == 1) hotel(x + w - 7, cy - 6, 1);
                else hotel(x + 1, cy - 6, 1);
            } else for (i = 0; i < n; i++) {
                if (sd == 0) house(x + 1 + i * 4 + (i > 1), y + 1);
                else if (sd == 2) house(x + 1 + i * 4 + (i > 1), y + h - 8);
                else if (sd == 1) house(x + w - 8, y + 1 + i * 4 + (i > 1) - 1);
                else house(x + 1, y + 1 + i * 4 + (i > 1) - 1);
            }
        }
    }
}

void draw_board(void) {
    int i;
    copy_img(board_img, 256, 256, 0, 0, 0, 0, 256, 256);
    for (i = 0; i < 40; i++) if (G.owner[i] >= 0) draw_square(i);
}

/* ---------------- side panel ---------------- */
void draw_player_box(int p) {
    int y = BY + p * 54, x = PANEL_X;
    Player *pl = &G.pl[p];
    char b[16];
    fill_rect(x, y, 64, 52, C_BLACK);
    if (pl->type == PT_NONE) { dither_rect(x + 1, y + 1, 62, 50, C_DSLATE, C_SLATE); return; }
    bevel(x + 1, y + 1, 62, 50, C_SLATE, 3, C_DSLATE);
    if (p == G.cur && in_game) { frame_rect(x, y, 64, 52, C_GOLD); frame_rect(x + 1, y + 1, 62, 50, 19); }
    fill_rect(x + 3, y + 3, 18, 16, C_BLACK);
    bevel(x + 4, y + 4, 16, 14, C_DSLATE, player_col[p], C_BLACK);
    draw_token_icon(x + 5, y + 4, pl->token, player_col[p]);
    draw_text(x + 24, y + 3, player_name[p], C_WHITE, -1);
    draw_mini(x + 24, y + 13, pl->type == PT_HUMAN ? "HUMAN" : pl->type == PT_EASY ? "CPU EASY" : "CPU NORM", C_GREY);
    if (pl->bankrupt) { draw_text(x + 4, y + 26, "BUST!", C_RED, -1); return; }
    sfmt(b, "%l", pl->money);
    fill_rect(x + 5, y + 23, 7, 9, C_BLACK); fill_rect(x + 4, y + 24, 9, 7, C_BLACK);
    fill_rect(x + 5, y + 24, 7, 7, C_GOLD); put_pixel(x + 6, y + 25, 19);
    draw_mini(x + 7, y + 25, "S", C_DKBR);
    draw_text(x + 17, y + 25, b, C_BLACK, -1);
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
    fill_rect(x, y, 64, 32, C_BLACK);
    bevel(x + 1, y + 1, 62, 30, C_SLATE, 3, C_DSLATE);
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
    fill_rect(PANEL_X - 2, 0, 66, 256, C_DWOOD);
    if (!in_game || 1) {
        int y;
        for (y = 0; y < 256; y += 2) fill_rect(PANEL_X - 2, y, 66, 1, (y & 6) ? C_WOOD : C_DWOOD);
    }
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
