/* Stronkie's Opoly - game state and rules
   Created By Mark Stronks, Stronkie Soft (c) 2026 */
#ifndef GAME_H
#define GAME_H
#include "hw.h"

#define VERSION "V0.4"
#ifdef DEMO
#define EDITION "DEMO"
#else
#define EDITION ""
#endif

/* square types */
enum { SQ_GO, SQ_PROP, SQ_STATION, SQ_UTIL, SQ_CHEST, SQ_CHANCE, SQ_TAX, SQ_JAIL, SQ_FREE, SQ_GOTOJAIL };
#define G_STATION 8
#define G_UTIL 9
#define G_NONE 15

typedef struct {
    u8 type, group;
    short price;
    short rent[6];
    short hcost;
    const char *name;
    const char *game;     /* which Stronkie Soft game it comes from */
    const char *l1, *l2;  /* short label on the board */
} Square;
extern const Square board[40];
extern const u8 group_col[10];
extern const char *const group_name[10];

/* player types */
enum { PT_NONE, PT_HUMAN, PT_EASY, PT_NORMAL };

typedef struct {
    u8 type, token, pos, in_jail;
    u8 jail_turns, jail_cards, bankrupt, skip_turn;
    s32 money;
    short last_offer_round;
    short pad;
} Player;

typedef struct {
    u32 magic;
    Player pl[4];
    s8 owner[40];          /* -1 bank */
    u8 houses[40];         /* 0..4, 5 = hotel */
    u8 mortg[40];
    u8 chance[16], chest[16];
    u8 chance_i, chest_i;
    u8 chance_out, chest_out;   /* jail-free card taken out of the deck (holder +1) */
    u8 cur;
    u8 fast, timer_on, auctions;
    short round;
    s32 timer_frames;      /* fast mode: frames left */
    u8 dice[2];
    u8 nplayers;
    u8 pad2;
} Game;
extern Game G;
#define SAVE_MAGIC 0x53544f31   /* 'STO1' */

/* screen layout (V0.3) */
#define VIEW_H 186
#define LANE_Y 50
#define STRIP_Y 98
#define TICK_Y 186
#define HUD_Y 196
#define CX0 8           /* the popup window */
#define CY0 4
#define CWID 304
#define CHT 92
#define C_SKY C_DKBR
void square_rect(int sq, int *x, int *y, int *w, int *h);
int camera_hit(int x, int y);
void draw_board(void);
void draw_square(int sq);
void draw_panel(void);
void draw_player_box(int p);
void draw_timer(void);
void token_place_all(void);
void token_place(int p, int sq);
void token_hide(int p);
int token_sprite(int p);
void camera_render(void);
void camera_goto(int sq, int animate);
void camera_hop(int p, int from);
void view_toggle(void);
void view_peek(void);
void anim_begin(void);
void anim_frame(void (*render)(void));
void anim_end(void);
extern int wrap_cols;
void ui_next_popup(int h);
extern int view_mode;
extern int popup_h;
void popup_open(int h);
void popup_close(void);
void dice_roll_anim(int a, int b);
void die_at(int x, int y, int v, int big);
void coin_fly(int from, int to);
void house_pop(int sq);
void ticker(const char *s);
void hud_tick(void);
void draw_token2x(int x, int y, int t, int body);
extern const u8 player_col[4];
extern char player_name[4][10];

/* rules (game.c) */
int group_count(int g);
int owns_group(int p, int g);
int group_has_houses(int g);
long rent_for(int sq, int dice);
long net_worth(int p);
long liquid_value(int p);
int can_build(int p, int sq);
int can_sell(int p, int sq);
int can_mortgage(int p, int sq);
int can_unmortgage(int p, int sq);
void do_build(int sq);
void do_sell(int sq);
void do_mortgage(int sq);
void do_unmortgage(int sq);
int active_players(void);
int count_owned(int p);
long mortgage_value(int sq);
long unmortgage_cost(int sq);
void give_money(int p, long n);
int pay(int p, long n, int creditor);   /* 0 = went bankrupt */
void auction(int sq);
void game_main(int loaded);
extern u8 dev_mode, can_save, in_game;
extern long title_jmp[16];
extern s8 dev_dice;

/* ui.c */
typedef struct { short x, y, w, h; const char *label; s8 id; u8 on; } Button;
#define UI_BOARD 1
#define UI_ESC (-2)
void centre_clear(void);
void centre_idle(void);
void ui_head(void);
void centre_logo(int y);
int ui_run(Button *b, int n, int flags, int focus);
void ui_layout(Button *b, int n, int y);
void ui_wrap(int y, const char *s, int col, int maxlines);
int ui_message(const char *s, int human);        /* shows text + OK (humans) or waits */
int ui_ask(const char *s, const char *a, const char *b);   /* returns 0 = a, 1 = b */
void show_card(int sq, int owner_line);
void dice_draw(int a, int b);
void ai_wait(int frames);
int any_human(void);
void manage_screen(int p, long owe);
void trade_screen(int p);
int trade_offer_to(int from, int to, u32 give, u32 get, long money);
extern int sel_sq;
void highlight_square(int sq);

/* ai.c */
int ai_buy(int p, int sq);
long ai_auction_max(int p, int sq);
int ai_jail_pay(int p);
void ai_manage(int p);
void ai_raise(int p, long need);
int ai_accept_trade(int to, int from, u32 give, u32 get, long money);
void ai_try_trade(int p);
long prop_value_for(int p, int sq);

/* main.c */
void ingame_menu(void);
void pause_screen(void);
void title_menu(void);
int save_game(void);
int load_game(void);
#endif
