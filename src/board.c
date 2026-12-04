/* Stronkie's Opoly - the board: all 40 squares from the Stronkie Universe,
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

/* ===================================================================== V0.3 look
   The screen:   y   0..185  the view: the CAMERA (big street tiles that scroll along
                              with the tokens, which hop on top of them, under a copper sky)
                              or the tilted BOARD overview
                 y 186..195  the ticker line (messages, round, timer)
                 y 196..255  the HUD: one panel per player (face, coins, what they own) */
#include "v3gfx.h"
#include "sound.h"
#include "assets.h"

int view_mode;                 /* 0 camera, 1 board overview */
static int cam_px = 32;        /* board pixel at the centre of the screen (64 per square) */
static u8 popup_on;
static u8 tokmask[10][3][TOKEN_H * 2][4];
static long shown_money[4];
static char tick_txt[44];
static short tick_len, tick_shown;
static s8 hop_p = -1;
static short hop_x, hop_y;
static u8 dice_shown;
extern u8 paused;

void square_rect(int sq, int *x, int *y, int *w, int *h) {   /* where a tile is on screen (camera) */
    int left = cam_px - 160, k, sx;
    *y = STRIP_Y; *w = TILE_W; *h = TILE_H; *x = -1000;
    for (k = -1; k <= 1; k++) {
        sx = sq * TILE_W + k * 40 * TILE_W - left - TILE_W / 2 + TILE_W / 2;
        sx = sq * TILE_W + k * 40 * TILE_W - left;
        if (sx > -TILE_W && sx < SCR_W) { *x = sx; return; }
    }
}
int camera_hit(int x, int y) {
    int sq;
    if (view_mode || y < STRIP_Y || y >= STRIP_Y + TILE_H) return -1;
    for (sq = 0; sq < 40; sq++) {
        int sx, sy, w, h;
        square_rect(sq, &sx, &sy, &w, &h);
        if (x >= sx && x < sx + w) return sq;
    }
    return -1;
}

static void init_tokens(void) {
    int t, r, c;
    static u8 done;
    if (done) return;
    done = 1;
    for (t = 0; t < 10; t++) for (r = 0; r < TOKEN_H; r++) {
        u16 a = token_gfx[(t * TOKEN_H + r) * 2], b = token_gfx[(t * TOKEN_H + r) * 2 + 1];
        for (c = 0; c < 16; c++) {
            int v = ((a >> (15 - c)) & 1) | (((b >> (15 - c)) & 1) << 1);
            if (v) {
                int bx = (c * 2) >> 3, bit = 0xc0 >> ((c * 2) & 7);
                tokmask[t][v - 1][r * 2][bx] |= bit;
                tokmask[t][v - 1][r * 2 + 1][bx] |= bit;
            }
        }
    }
}
/* a 2x token as a cookie (mask + 5 planes, 5 bytes wide), cached per token, colour and shift */
#define TKW 6
void cookie_put(u8 *dst, const u8 *mask, const u8 *data, long rows, long np, long planesize);
static u8 tk_cache[12][6][TOKEN_H * 2][TKW] __attribute__((aligned(4)));
static short tk_tok[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
static s8 tk_col[8], tk_sh[8];
static int token_cookie(int t, int body, int sh) {
    int i, r, b, p, slot;
    static u8 next;
    for (i = 0; i < 8; i++) if (tk_tok[i] == t && tk_col[i] == body && tk_sh[i] == sh) return i;
    slot = next; next = (next + 1) & 7;
    tk_tok[slot] = t; tk_col[slot] = body; tk_sh[slot] = sh;
    init_tokens();
    for (r = 0; r < TOKEN_H * 2; r++) {
        u8 pm[6][TKW];
        for (b = 0; b < TKW; b++) {
            u8 m0 = b < 4 ? tokmask[t][0][r][b] : 0, m1 = b < 4 ? tokmask[t][1][r][b] : 0, m2 = b < 4 ? tokmask[t][2][r][b] : 0;
            pm[0][b] = m0 | m1 | m2;
            for (p = 0; p < 5; p++) pm[1 + p][b] = ((body >> p) & 1 ? m2 : 0) | ((C_WHITE >> p) & 1 ? m1 : 0);
        }
        for (p = 0; p < 6; p++) for (b = 0; b < TKW; b++)
            tk_cache[slot][p][r][b] = (pm[p][b] >> sh) | (b && sh ? (u8)(pm[p][b - 1] << (8 - sh)) : 0);
    }
    return slot;
}
void draw_token2x(int x, int y, int t, int body) {
    int sh = x & 7, bx = x >> 3, c, r, b, p, np = surf->np, r0 = 0, r1 = TOKEN_H * 2, b0 = 0, b1 = TKW;
    c = token_cookie(t, body, sh);
    if (y < 0) r0 = -y;
    if (y + r1 > SCR_H) r1 = SCR_H - y;
    if (bx < 0) b0 = -bx;
    if (bx + b1 > 40) b1 = 40 - bx;
    if (b0 == 0 && b1 == TKW && !(bx & 1) && r0 == 0 && r1 == TOKEN_H * 2 && np == 5 && surf->pl[1] == surf->pl[0] + PLANE) {
        cookie_put(surf->pl[0] + (y + r0) * 40 + bx, tk_cache[c][0][r0], tk_cache[c][1][r0], r1 - r0, 5, PLANE);
        return;
    }
    for (p = 0; p < np; p++) {
        u8 *row = surf->pl[p] + (y + r0) * 40 + bx;
        const u8 *mk = tk_cache[c][0][r0], *v = tk_cache[c][1 + p][r0];
        for (r = r0; r < r1; r++, row += 40, mk += TKW, v += TKW)
            for (b = b0; b < b1; b++) { u8 m = mk[b]; if (m) row[b] = (row[b] & ~m) | v[b]; }
    }
}

/* ---------------- dice ---------------- */
static void die_draw(int x, int y, int v, int big);
/* dice faces as cookies (made once by drawing them off screen in the back buffer) */
static u8 dc_made[2][7];
static u8 dc_slot[2][7];
static u8 dice_cache[14][6][TOKEN_H * 2][TKW] __attribute__((aligned(4)));
static u8 scratch_mem[5][40 * 28];
static void dice_cookie(int v, int big) {
    Surface *o = surf, sc;
    int r, b, p, k = big * 7 + v, rows = big ? 26 : 19;
    for (p = 0; p < 5; p++) sc.pl[p] = scratch_mem[p];
    sc.np = 5;
    surf = &sc;
    fill_rect(0, 0, 48, 28, 31);
    die_draw(0, 0, v, big);
    for (r = 0; r < TOKEN_H * 2; r++) for (b = 0; b < TKW; b++) {
        u8 m = 0, pv[5];
        for (p = 0; p < 5; p++) pv[p] = r < rows ? scratch_mem[p][r * 40 + b] : 0;
        if (r < rows) m = (u8)~(pv[0] & pv[1] & pv[2] & pv[3] & pv[4]);   /* colour 31 = see-through */
        dice_cache[k][0][r][b] = m;
        for (p = 0; p < 5; p++) dice_cache[k][1 + p][r][b] = pv[p] & m;
    }
    surf = o;
    dc_made[big][v] = 1;
    (void)dc_slot;
}
void die_at(int x, int y, int v, int big) {
    int k = big * 7 + v;
    if (v < 0 || v > 6 || (x & 15) || x < 0 || x + 32 > SCR_W || y < 0 || y + 28 > SCR_H || surf->pl[1] != surf->pl[0] + PLANE) { die_draw(x, y, v, big); return; }
    if (!dc_made[big][v]) dice_cookie(v, big);
    cookie_put(surf->pl[0] + y * 40 + (x >> 3), dice_cache[k][0][0], dice_cache[k][1][0], TOKEN_H * 2, 5, PLANE);
}
static void die_draw(int x, int y, int v, int big) {
    static const u16 grid[7] = { 0, 0x010, 0x101, 0x111, 0x145, 0x155, 0x16d };
    int s = big ? 22 : 15, r, c, g = big ? 6 : 4, ps = big ? 4 : 2;
    fill_rect(x + 3, y + 3, s, s, C_DKBR);
    fill_rect(x + 1, y, s - 2, s, C_BLACK); fill_rect(x, y + 1, s, s - 2, C_BLACK);
    fill_rect(x + 1, y + 1, s - 2, s - 2, C_WHITE);
    fill_rect(x + 2, y + s - 3, s - 3, 2, C_CREAM); fill_rect(x + s - 3, y + 2, 2, s - 4, C_CREAM);
    if (v < 1 || v > 6) return;
    for (r = 0; r < 3; r++) for (c = 0; c < 3; c++)
        if (grid[v] & (1 << (r * 3 + c))) fill_rect(x + (big ? 3 : 2) + c * g, y + (big ? 3 : 2) + r * g, ps, ps, v == 1 ? C_RED : C_BLACK);
}

/* ---------------- the camera ---------------- */
static void tile_overlay(int sq, int sx) {
    const Square *s = &board[sq];
    int i, o = G.owner[sq];
    if (o >= 0) {
        int c = G.mortg[sq] ? C_GREY : player_col[o];
        int x0 = sx + 1 > 0 ? sx + 1 : 0, x1 = sx + TILE_W - 1 < SCR_W ? sx + TILE_W - 1 : SCR_W;
        if (x1 > x0) {
            fill_rect(x0, STRIP_Y + TILE_H - 6, x1 - x0, 5, C_BLACK);
            fill_rect(x0, STRIP_Y + TILE_H - 5, x1 - x0, 3, c);
        }
        if (G.mortg[sq] && sx + 10 >= 0 && sx + 54 <= SCR_W) { fill_rect(sx + 10, STRIP_Y + 46, 44, 9, C_BLACK); draw_mini(sx + 13, STRIP_Y + 48, "MORTGAGE", C_WHITE); }
    }
    if (s->type == SQ_PROP && G.houses[sq]) {
        int n = G.houses[sq];
        if (n == 5) {
            int hx = sx + 20;
            if (hx >= 0 && hx + 24 <= SCR_W) {
                fill_rect(hx, STRIP_Y + 1, 24, 12, C_BLACK); fill_rect(hx + 1, STRIP_Y + 2, 22, 10, C_GREEN);
                fill_rect(hx + 1, STRIP_Y + 2, 22, 2, C_LGRN);
                for (i = 0; i < 4; i++) fill_rect(hx + 3 + i * 5, STRIP_Y + 6, 2, 3, C_CREAM);
            }
        } else for (i = 0; i < n; i++) {
            int hx = sx + 4 + i * 15;
            if (hx < 0 || hx + 12 > SCR_W) continue;
            fill_rect(hx + 1, STRIP_Y + 5, 10, 7, C_BLACK); fill_rect(hx + 2, STRIP_Y + 6, 8, 5, C_PRED);
            fill_rect(hx + 3, STRIP_Y + 3, 6, 2, C_BLACK); fill_rect(hx + 5, STRIP_Y + 1, 2, 2, C_BLACK);
            fill_rect(hx + 4, STRIP_Y + 4, 4, 1, C_DKRED); fill_rect(hx + 5, STRIP_Y + 8, 2, 3, C_DKRED);
        }
    }
}

static void draw_tiles(void) {
    int left = cam_px - 160, k, p;
    int k0, off;
    while (left < 0) left += 40 * TILE_W;
    while (left >= 40 * TILE_W) left -= 40 * TILE_W;
    off = left >> 3;
    for (p = 0; p < surf->np; p++)
        fast_copy40(strip_img + p * STRIP_PLANE + off, surf->pl[p] + STRIP_Y * 40, STRIP_ROWB, TILE_H);
    left = cam_px - 160;
    k0 = (left >= 0 ? left / TILE_W : -((-left + TILE_W - 1) / TILE_W));
    for (k = k0; k <= k0 + 6; k++) {
        int sx = k * TILE_W - left, sq = ((k % 40) + 40) % 40;
        if (sx <= -TILE_W || sx >= SCR_W) continue;
        tile_overlay(sq, sx);
        if (sq == sel_sq && sx >= 0 && sx + TILE_W <= SCR_W) {
            frame_rect(sx, STRIP_Y, TILE_W, TILE_H, C_GOLD); frame_rect(sx + 1, STRIP_Y + 1, TILE_W - 2, TILE_H - 2, C_PYEL);
        }
    }
    /* the table edge under the tiles */
    fill_rect(0, STRIP_Y + TILE_H, SCR_W, VIEW_H - STRIP_Y - TILE_H, C_DKBR);
    fill_rect(0, STRIP_Y + TILE_H, SCR_W, 1, C_BLACK);
}

static void draw_lane(void) {
    int p, i = 0, n = 0, pass, top = popup_on ? CY0 + popup_h + 4 : LANE_Y;
    if (top < STRIP_Y) fill_rect(0, top, SCR_W, STRIP_Y - top, C_SKY);
    if (top > STRIP_Y - 1 - TOKEN_H * 2 - 4) return;
    (void)i; (void)n;
    for (pass = 0; pass < 2; pass++) for (p = 0; p < 4; p++) {
        static const s8 ox[4] = { 0, 32, 4, 20 }, oy[4] = { 0, 0, -10, -10 };
        int sq, sx, sy, w, h, k, slot = 0, cnt = 0;
        if (G.pl[p].type == PT_NONE || G.pl[p].bankrupt || p == hop_p) continue;
        sq = G.pl[p].pos;
        for (k = 0; k < 4; k++) if (G.pl[k].type != PT_NONE && !G.pl[k].bankrupt && k != hop_p && G.pl[k].pos == sq) { if (k < p) slot++; cnt++; }
        if ((slot >= 2) != (pass == 0)) continue;
        square_rect(sq, &sx, &sy, &w, &h);
        if (sx < -40) continue;
        sx += cnt == 1 ? 16 : ox[slot];
        if (sx < 0 || sx > SCR_W - 32) continue;
        if (!oy[slot]) fill_rect(sx + 6, STRIP_Y - 1, 20, 2, C_DKBR);              /* shadow */
        draw_token2x(sx, STRIP_Y - 1 - TOKEN_H * 2 + oy[slot], G.pl[p].token, player_col[p]);
    }
    if (hop_p >= 0) {
        int sh = 20 - (STRIP_Y - 1 - TOKEN_H * 2 - hop_y) / 3;
        if (sh < 8) sh = 8;
        fill_rect(hop_x + 16 - sh / 2, STRIP_Y - 1, sh, 2, C_DKBR);
        draw_token2x(hop_x, hop_y, G.pl[hop_p].token, player_col[hop_p]);
    }
}

static void draw_sky(void) {
    fill_rect(0, 0, SCR_W, LANE_Y, C_SKY);
    if (!popup_on) {
        int i;
        for (i = 0; i < 18; i++) put_pixel((i * 73 + 17) % 320, (i * 37 + 5) % (LANE_Y - 4), (i & 3) ? C_CREAM : C_PYEL);
    }
}

/* ---- double buffered animation of the view (front = scr_game, back = scr_back) ---- */
static u8 showing_back;
static int anim_rows = VIEW_H;
void anim_rows_next(int rows) { anim_rows = rows; }   /* only these top rows are kept, the rest is redrawn */
void anim_begin(void) {
    int pl;
    if (anim_rows > 0) for (pl = 0; pl < 5; pl++) memcpy(scr_back.pl[pl], scr_game.pl[pl], anim_rows * 40);
    anim_rows = VIEW_H;
    showing_back = 0;
}
static int lane_top(void) { return popup_on ? CY0 + popup_h + 4 : LANE_Y; }
void anim_frame(void (*render)(void)) {
    Surface *t = showing_back ? &scr_game : &scr_back;
    surf = t;
    render();
    surf = &scr_game;
    showing_back = t == &scr_back;
    view_show(showing_back);
    wait_frame();
}
void anim_end(void) {
    int pl;
    if (showing_back) {
        for (pl = 0; pl < 5; pl++) memcpy(scr_game.pl[pl], scr_back.pl[pl], VIEW_H * 40);
        view_show(0);
        showing_back = 0;
        wait_frame();
    }
}
static void render_lane_tiles(void) { draw_lane(); draw_tiles(); }

static void overview_render(void);
void camera_render(void) {
    if (surf != &scr_game) return;
    if (view_mode) { overview_render(); return; }
    if (!popup_on) draw_sky();
    draw_lane();
    draw_tiles();
}
void draw_board(void) { camera_render(); }
void draw_square(int sq) { (void)sq; camera_render(); }

static void hide_token_sprites(void) { int p; for (p = 0; p < 4; p++) sprite_pos(token_sprite(p), 0, -100); }

/* pan the camera to a square (animate: slide 16 pixels a frame) */
void camera_goto(int sq, int animate) {
    int target = sq * TILE_W + TILE_W / 2, d;
    if (view_mode) { view_mode = 0; hide_token_sprites(); }
    d = target - cam_px;
    while (d > 20 * TILE_W) d -= 40 * TILE_W;
    while (d < -20 * TILE_W) d += 40 * TILE_W;
    if (!animate || d > 6 * TILE_W || d < -6 * TILE_W || surf != &scr_game) { cam_px = target; camera_render(); return; }
    if (!d) { camera_render(); return; }
    anim_rows_next(lane_top() < STRIP_Y ? lane_top() : STRIP_Y);
    anim_begin();
    while (d) {
        int s = d > 0 ? (d > 32 ? 32 : d) : (d < -32 ? -32 : d);
        cam_px += s; d -= s;
        anim_frame(render_lane_tiles);
    }
    if (showing_back) anim_frame(render_lane_tiles);   /* end on the front screen */
    anim_end();
    cam_px = target;
}

/* one hop of a token to the next square, the camera follows */
void camera_hop(int p, int from) {
    int f, frames = 4;
    static const s8 arc[4] = { 9, 14, 9, 0 };
    if (view_mode) { view_mode = 0; hide_token_sprites(); popup_on = 0; camera_render(); }
    if (popup_on) { popup_on = 0; }
    if (cam_px != from * TILE_W + TILE_W / 2) camera_goto(from, 0);
    anim_rows_next(lane_top() < STRIP_Y ? lane_top() : STRIP_Y);
    anim_begin();
    hop_p = p;
    for (f = 0; f < frames; f++) {
        cam_px += TILE_W / frames;
        hop_x = 160 - 16; hop_y = STRIP_Y - 1 - TOKEN_H * 2 - arc[f];
        anim_frame(render_lane_tiles);
    }
    cam_px = ((from + 1) % 40) * TILE_W + TILE_W / 2;
    hop_p = -1;
    anim_end();
}

/* the tilted board */
static void overview_render(void) {
    int sq, p;
    copy_img(over_img, OVER_W, OVER_H, 0, 0, 0, 0, OVER_W, OVER_H);
    fill_rect(0, OVER_H, SCR_W, VIEW_H - OVER_H, C_SKY);
    for (sq = 0; sq < 40; sq++) if (G.owner[sq] >= 0) {
        int x = over_pos[sq * 2], y = over_pos[sq * 2 + 1], i;
        fill_rect(x - 4, y + 2, 9, 5, C_BLACK);
        fill_rect(x - 3, y + 3, 7, 3, G.mortg[sq] ? C_GREY : player_col[G.owner[sq]]);
        for (i = 0; i < G.houses[sq] && i < 4; i++) fill_rect(x - 4 + i * 2, y - 2, 2, 3, C_PRED);
        if (G.houses[sq] == 5) fill_rect(x - 3, y - 2, 7, 3, C_GREEN);
    }
    for (p = 0; p < 4; p++) {
        if (G.pl[p].type == PT_NONE || G.pl[p].bankrupt) { token_hide(p); continue; }
        sprite_set_token(token_sprite(p), G.pl[p].token);
        sprite_pos(token_sprite(p), over_pos[G.pl[p].pos * 2] - 6 + ((p & 1) ? 4 : -4), over_pos[G.pl[p].pos * 2 + 1] - 12 + ((p & 2) ? 3 : -3));
    }
}
/* B key / BOARD button: a look at the whole tilted board, then back to what was there */
static u8 peek_buf[5][VIEW_H * 40];
void view_peek(void) {
    int pl, i;
    if (surf != &scr_game || view_mode) return;
    for (pl = 0; pl < 5; pl++) memcpy(peek_buf[pl], surf->pl[pl], VIEW_H * 40);
    view_mode = 1;
    overview_render();
    draw_mini(4, 178, "B / FIRE: BACK", C_CREAM);
    flush_input();
    for (;;) {
        int k;
        wait_frame();
        k = get_key();
        if (k >= 0 || fire_hit || lmb_hit) break;
    }
    flush_input();
    view_mode = 0;
    hide_token_sprites();
    for (pl = 0; pl < 5; pl++) memcpy(surf->pl[pl], peek_buf[pl], VIEW_H * 40);
    (void)i;
}
void view_toggle(void) {
    view_mode ^= 1;
    if (!view_mode) hide_token_sprites();
    popup_on = 0;
    camera_render();
}

/* ---------------- popups (the window over the sky) ---------------- */
int popup_h = 92;
void popup_open(int h) {
    if (view_mode) { view_mode = 0; hide_token_sprites(); draw_lane(); draw_tiles(); }
    if (popup_on && h < popup_h) { popup_on = 0; draw_lane(); }
    popup_on = 1; popup_h = h;
    fill_rect(CX0 + 3, CY0 + 3, CWID, h, C_DKBR);
    fill_rect(CX0, CY0, CWID, h, C_BLACK);
    bevel(CX0 + 1, CY0 + 1, CWID - 2, h - 2, C_CREAM, C_WHITE, C_MSHADE);
    frame_rect(CX0 + 2, CY0 + 2, CWID - 4, h - 4, C_GOLD);
}
void popup_close(void) {
    if (!popup_on) return;
    popup_on = 0;
    if (surf != &scr_game) return;
    if (view_mode) { overview_render(); return; }
    draw_sky(); draw_lane();
}

/* ---------------- dice roll animation (in the sky) ---------------- */
static int dz_f, dz_a, dz_b;
static void render_dice(void) {
    int f = dz_f, x = 32 + f * 16, bounce, y;
    static const u8 bnc[14] = { 40, 26, 12, 0, 8, 12, 8, 0, 4, 6, 4, 0, 0, 0 };
    bounce = bnc[f];
    y = 62 - bounce;
    fill_rect(0, 12, SCR_W, LANE_Y - 12, C_SKY);
    draw_lane();
    fill_rect(x + 4, 89, 20, 2, C_DKBR); fill_rect(x + 36, 89, 20, 2, C_DKBR);   /* shadows */
    die_at(x, y, f < 12 ? 1 + rndn(6) : dz_a, 1);
    die_at(x + 32, y + 2, f < 12 ? 1 + rndn(6) : dz_b, 1);
}
void dice_roll_anim(int a, int b) {
    int f;
    popup_close();
    if (view_mode) view_toggle();
    dz_a = a; dz_b = b;
    fill_rect(0, 0, SCR_W, LANE_Y, C_SKY);
    anim_begin();
    for (f = 0; f < 14; f++) { dz_f = f; anim_frame(render_dice); }
    for (f = 0; f < 12; f++) wait_frame();
    anim_end();
    dice_shown = 1;
    surf = &scr_game;
    draw_sky(); draw_lane();
    {
        char t[40];
        sfmt(t, "%s ROLLS %d + %d = %d%s", player_name[G.cur], a, b, a + b, a == b ? "  DOUBLES!" : "");
        ticker(t);
    }
}

/* ---------------- flying coin (sprite 1) ---------------- */
static const u16 coin_gfx[TOKEN_H * 2] = {
    0x0f00, 0x0000, 0x30c0, 0x0f00, 0x4020, 0x3fc0, 0x4f20, 0x30c0, 0x8a10, 0x75e0, 0x8a10, 0x75e0, 0x8f10, 0x70e0,
    0x8110, 0x7ee0, 0x4f20, 0x30c0, 0x4020, 0x3fc0, 0x30c0, 0x0f00, 0x0f00, 0x0000, 0, 0, 0, 0 };
static int panel_cx(int p) { return p < 0 ? 160 : p * 80 + 52; }
void coin_fly(int from, int to) {
    int f, n = 14, x0, y0, x1, y1;
    if (surf != &scr_game || paused) return;
    sprite_set_gfx(1, coin_gfx);
    x0 = from < 0 ? 160 : panel_cx(from); y0 = from < 0 ? 40 : HUD_Y + 10;
    x1 = to < 0 ? 160 : panel_cx(to); y1 = to < 0 ? 40 : HUD_Y + 10;
    if (from >= 0 && to < 0) { x1 = 160; y1 = -20; }
    if (from < 0) { x0 = 150; y0 = 60; }
    for (f = 0; f <= n; f++) {
        int x = x0 + (x1 - x0) * f / n, y = y0 + (y1 - y0) * f / n - (f * (n - f)) * 2;
        sprite_pos(1, x - 6, y - 6);
        wait_frame();
    }
    sprite_pos(1, 0, -100);
}

/* ---------------- a house drops onto the tile ---------------- */
static int hp_y;
static void render_house(void) {
    int y = hp_y, x = 160 - 6;
    render_lane_tiles();
    fill_rect(x + 1, y + 5, 10, 7, C_BLACK); fill_rect(x + 2, y + 6, 8, 5, C_PRED);
    fill_rect(x + 3, y + 3, 6, 2, C_BLACK); fill_rect(x + 5, y + 1, 2, 2, C_BLACK);
}
void house_pop(int sq) {
    int f;
    if (surf != &scr_game) return;
    popup_close();
    camera_goto(sq, 1);
    anim_rows_next(lane_top() < STRIP_Y ? lane_top() : STRIP_Y);
    anim_begin();
    for (f = 0; f < 10; f++) { hp_y = STRIP_Y - 44 + f * 5; anim_frame(render_house); }
    anim_end();
    camera_render();
}

/* ---------------- ticker + HUD ---------------- */
void ticker(const char *s) {
    int n = 0;
    while (s[n] && n < (dev_mode ? 34 : 36)) { tick_txt[n] = s[n]; n++; }
    tick_txt[n] = 0;
    str_upper(tick_txt);
    tick_len = n; tick_shown = 0;
    if (surf == &scr_game) fill_rect(0, TICK_Y, 296, 10, C_SKY);
}
void draw_timer(void) {
    char b[16];
    if (surf != &scr_game) return;
    fill_rect(296, TICK_Y, 24, 10, C_SKY);
    if (G.timer_on) {
        long s = G.timer_frames / 50;
        if (s < 0) s = 0;
        fill_rect(258, TICK_Y, 62, 10, C_SKY);
        sfmt(b, "%d:%c%c", (int)(s / 60), '0' + (int)(s % 60) / 10, '0' + (int)(s % 60) % 10);
        draw_text(318 - strlen(b) * 8, TICK_Y + 1, b, s < 120 ? C_PRED : C_GOLD, -1);
    } else {
        sfmt(b, "R%d", G.round);
        draw_mini(318 - strlen(b) * 4, TICK_Y + 3, b, C_CREAM);
    }
    if (dev_mode) draw_mini(282, TICK_Y + 3, "DEV", C_PRED);
}

/* the player panels are drawn in the (never shown) HUD part of the back screen and then
   copied to the front in one go, so they never flash while being redrawn */
static Surface *hud_in(void) { Surface *o = surf; surf = &scr_back; return o; }
static void hud_out(Surface *o, int y0, int h) {
    int p;
    for (p = 0; p < 5; p++) fast_copy40(scr_back.pl[p] + y0 * 40, scr_game.pl[p] + y0 * 40, 40, h);
    surf = o;
}
static void money_raw(int p) {
    char b[12];
    int x = p * 80, y = HUD_Y;
    fill_rect(x + 46, y + 15, 32, 9, C_SLATE);
    sfmt(b, "%l", shown_money[p]);
    draw_text(x + 47, y + 16, b, C_BLACK, -1);
    draw_text(x + 46, y + 15, b, G.pl[p].money < 0 ? C_PRED : C_WHITE, -1);
}
static void money_text(int p) { Surface *o = hud_in(); money_raw(p); hud_out(o, HUD_Y + 15, 10); }

extern const s8 own_idx[40];
extern const u8 own_sq[28];
static void box_raw(int p);
void draw_player_box(int p) {
    Surface *o;
    if (surf != &scr_game) return;
    o = hud_in();
    box_raw(p);
    hud_out(o, HUD_Y, 60);
}
static void box_raw(int p) {
    int x = p * 80, y = HUD_Y, i;
    Player *pl = &G.pl[p];
    fill_rect(x, y, 80, 60, C_BLACK);
    if (pl->type == PT_NONE) { dither_rect(x + 1, y + 1, 78, 58, C_DSLATE, C_SLATE); return; }
    bevel(x + 1, y + 1, 78, 58, C_SLATE, 3, C_DSLATE);
    if (p == G.cur && in_game) { frame_rect(x, y, 80, 60, C_GOLD); frame_rect(x + 1, y + 1, 78, 58, C_PYEL); }
    /* face */
    fill_rect(x + 4, y + 4, 36, 32, C_BLACK);
    bevel(x + 5, y + 5, 34, 30, C_DSLATE, player_col[p], C_BLACK);
    draw_token2x(x + 6, y + 6, pl->token, player_col[p]);
    draw_text_shadow(x + 44, y + 4, player_name[p], C_WHITE, C_BLACK);
    if (pl->bankrupt) { draw_text_shadow(x + 44, y + 16, "BUST", C_PRED, C_BLACK); return; }
    fill_rect(x + 43, y + 15, 2, 9, C_SLATE);
    money_raw(p);
    draw_mini(x + 44, y + 27, pl->type == PT_HUMAN ? "HUMAN" : pl->type == PT_EASY ? "CPU EASY" : "CPU NORM", C_CREAM);
    if (pl->in_jail) draw_mini(x + 4, y + 39, "JAIL", C_ORANGE);
    else if (pl->skip_turn) draw_mini(x + 4, y + 39, "SKIP", C_ORANGE);
    if (pl->jail_cards) { char b[8]; sfmt(b, "FREE%d", pl->jail_cards); draw_mini(x + 56, y + 39, b, C_GOLD); }
    /* what they own: 28 little squares in the colour of each street */
    for (i = 0; i < 28; i++) {
        int sq = own_sq[i], cx = x + 5 + (i % 14) * 5, cy = y + 46 + (i / 14) * 6;
        int g = board[sq].group, c = g < 8 ? group_col[g] : (g == G_STATION ? C_BLACK : C_GREY);
        if (G.owner[sq] == p) { fill_rect(cx, cy, 4, 5, c); if (G.mortg[sq]) put_pixel(cx + 1, cy + 2, C_WHITE); }
        else { fill_rect(cx, cy, 4, 5, C_DSLATE); put_pixel(cx + 1, cy + 2, c); }
    }
}

void draw_panel(void) {
    int p;
    if (surf != &scr_game) return;
    {
        Surface *o = hud_in();
        for (p = 0; p < 4; p++) { shown_money[p] = G.pl[p].money; box_raw(p); }
        hud_out(o, HUD_Y, 60);
    }
    fill_rect(0, TICK_Y, SCR_W, 10, C_SKY);
    tick_shown = 0;
    draw_timer();
}

void hud_tick(void) {
    int p;
    if (surf != &scr_game || !in_game) return;
    for (p = 0; p < 4; p++) if (shown_money[p] != G.pl[p].money && G.pl[p].type != PT_NONE && !G.pl[p].bankrupt) {
        long d = G.pl[p].money - shown_money[p], s = d / 5;
        if (s == 0) s = d > 0 ? 1 : -1;
        shown_money[p] += s;
        money_text(p);
    }
    if (tick_shown < tick_len) {
        int k;
        for (k = 0; k < 2 && tick_shown < tick_len; k++, tick_shown++)
            draw_char(4 + tick_shown * 8, TICK_Y + 1, tick_txt[tick_shown], C_GOLD, -1);
    }
}

#ifdef BENCH
u32 bench[6];
static u32 hs(void) { u32 t = *(volatile u8 *)0xbfe801; u32 v = ((*(volatile u32 *)0xdff004) >> 8) & 0x1ff; return t * 313 + v; }
void run_bench(void) {
    u32 t; int i;
    t = hs(); for (i = 0; i < 10; i++) draw_tiles(); bench[0] = hs() - t;
    t = hs(); for (i = 0; i < 10; i++) fill_rect(0, LANE_Y, SCR_W, 48, C_SKY); bench[1] = hs() - t;
    t = hs(); for (i = 0; i < 10; i++) draw_token2x(100, 70, 0, C_RED); bench[2] = hs() - t;
    t = hs(); for (i = 0; i < 10; i++) draw_lane(); bench[3] = hs() - t;
    t = hs(); for (i = 0; i < 10; i++) anim_begin(); bench[4] = hs() - t;
    t = hs(); dice_roll_anim(3, 4); bench[5] = hs() - t;
    t = hs(); dz_f = 3; render_dice(); bench[4] = hs() - t;
    t = hs(); for (i = 0; i < 10; i++) fill_rect(100, 20, 22, 22, 1); bench[0] = hs() - t;
    t = hs(); for (i = 0; i < 10; i++) rndn(6); bench[2] = hs() - t;
    t = hs(); render_lane_tiles(); bench[1] = hs() - t;
}
#endif
/* ---------------- tokens ---------------- */
static const u8 tok_spr[4] = { 2, 4, 6, 1 };
int token_sprite(int p) { return tok_spr[p]; }
void token_place(int p, int sq) { if (p == G.cur) camera_goto(sq, 1); else camera_render(); }
void token_hide(int p) { sprite_pos(tok_spr[p], 0, -100); }
void token_place_all(void) {
    if (!view_mode) hide_token_sprites();
    camera_render();
}
