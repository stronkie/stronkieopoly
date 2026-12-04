/* STRONKIE-OPOLY - rules: turns, dice, moving, buying, rent, cards, jail,
   auctions, houses/hotels, mortgages, bankruptcy, winning.
   Created By Mark Stronks, Stronkie Soft (c) 2026 */
#include "game.h"
#include "gfx.h"
#include "sound.h"

Game G;
u8 dev_mode, can_save, in_game;
long title_jmp[16];
s8 dev_dice;
static u8 roll_again;
static u8 game_over;

/* the 28 squares that can be owned, for trade masks */
const s8 own_idx[40] = { -1, 0, -1, 1, -1, 2, 3, -1, 4, 5, -1, 6, 7, 8, 9, 10, 11, -1, 12, 13,
                         -1, 14, -1, 15, 16, 17, 18, 19, 20, 21, -1, 22, 23, -1, 24, 25, -1, 26, -1, 27 };
const u8 own_sq[28] = { 1, 3, 5, 6, 8, 9, 11, 12, 13, 14, 15, 16, 18, 19, 21, 23, 24, 25, 26, 27, 28, 29, 31, 32, 34, 35, 37, 39 };

/* ---------------- cards ---------------- */
enum { CD_COLLECT, CD_PAY, CD_MOVE, CD_BACK, CD_JAIL, CD_JAILFREE, CD_AGAIN, CD_REPAIRS, CD_SKIP, CD_FROMEACH };
typedef struct { u8 type; short a, b; const char *text; } Card;
static const Card chance_cards[16] = {
    { CD_COLLECT, 150, 0, "Your RC car wins the RC Cup! Collect 150 coins." },
    { CD_PAY, 50, 0, "Ghost Zappers called you! Your house is haunted. Pay 50 coins." },
    { CD_COLLECT, 100, 0, "You found a bug in Dev Tycoon! Collect 100 coins." },
    { CD_BACK, 3, 0, "Your Snake grew too long! Go back 3 spaces." },
    { CD_PAY, 75, 0, "Space Trader deal went wrong! Pay 75 coins." },
    { CD_AGAIN, 0, 0, "Pinball high score! Roll again." },
    { CD_REPAIRS, 40, 115, "Pipe Panic! Pay 40 coins per house, 115 per hotel." },
    { CD_JAIL, 0, 0, "Battleship hit! Go to Ghost Trap Jail." },
    { CD_MOVE, 6, 0, "Summer Games gold medal! Advance to Summer Stadium." },
    { CD_COLLECT, 200, 0, "Slot Machine JACKPOT! Collect 200 coins." },
    { CD_SKIP, 0, 0, "Robot uprising! Lose a turn." },
    { CD_MOVE, 0, 0, "Time Arcade glitch! Travel back to START, collect 200 coins." },
    { CD_FROMEACH, 25, 0, "World of Stronkie festival! Every player pays you 25 coins." },
    { CD_COLLECT, 50, 0, "Tabletop night! Collect 50 coins." },
    { CD_MOVE, 1, 0, "Baseball home run! Advance to Baseball Dugout." },
    { CD_JAILFREE, 0, 0, "Get Out of Ghost Trap Jail Free! Keep this card until you need it." },
};
static const Card chest_cards[16] = {
    { CD_COLLECT, 100, 0, "Stronkie Soft birthday! Collect 100 coins." },
    { CD_COLLECT, 50, 0, "You helped polish a game in the December 2026 update! Collect 50 coins." },
    { CD_PAY, 25, 0, "Your beta testers found 10 bugs. Pay 25 coins for coffee." },
    { CD_COLLECT, 150, 0, "New PC port released! Collect 150 coins." },
    { CD_PAY, 60, 0, "Amiga 500 disk error! Pay 60 coins." },
    { CD_COLLECT, 75, 0, "Voted Best Dev in the Stronkie Universe. Collect 75 coins." },
    { CD_PAY, 30, 0, "Repair your Pinball machine. Pay 30 coins." },
    { CD_JAILFREE, 0, 0, "Get Out of Ghost Trap Jail Free! Keep this card until you need it." },
    { CD_COLLECT, 100, 0, "Clover Snake speedrun record! Collect 100 coins." },
    { CD_PAY, 20, 0, "Your StoneAge yo-yo snapped. Pay 20 coins for a new string." },
    { CD_FROMEACH, 10, 0, "Darts tournament bullseye! Collect 10 coins from every player." },
    { CD_PAY, 100, 0, "Rescue Tycoon sent an ambulance. Pay the hospital 100 coins." },
    { CD_REPAIRS, 25, 100, "Superpipes leak! Pay 25 coins per house, 100 per hotel." },
    { CD_MOVE, 0, 0, "Wurtel's magic wand zaps you to START. Collect 200 coins." },
    { CD_COLLECT, 25, 0, "Stronkie's Blocks: four lines at once! Collect 25 coins." },
    { CD_JAIL, 0, 0, "Busted by the Ghost Zappers! Go to Ghost Trap Jail." },
};

static void shuffle(u8 *d) {
    int i;
    for (i = 0; i < 16; i++) d[i] = i;
    for (i = 15; i > 0; i--) { int j = rndn(i + 1); u8 t = d[i]; d[i] = d[j]; d[j] = t; }
}

/* ---------------- rule helpers ---------------- */
int group_count(int g) { int i, n = 0; for (i = 0; i < 40; i++) if (board[i].group == g && own_idx[i] >= 0) n++; return n; }
static int owned_in_group(int p, int g) { int i, n = 0; for (i = 0; i < 40; i++) if (board[i].group == g && own_idx[i] >= 0 && G.owner[i] == p) n++; return n; }
int owns_group(int p, int g) { return g < 8 && owned_in_group(p, g) == group_count(g); }
int group_has_houses(int g) { int i; if (g >= 8) return 0; for (i = 0; i < 40; i++) if (board[i].group == g && G.houses[i]) return 1; return 0; }
static int group_min(int g) { int i, m = 9; for (i = 0; i < 40; i++) if (board[i].group == g && board[i].type == SQ_PROP && G.houses[i] < m) m = G.houses[i]; return m; }
static int group_max(int g) { int i, m = 0; for (i = 0; i < 40; i++) if (board[i].group == g && board[i].type == SQ_PROP && G.houses[i] > m) m = G.houses[i]; return m; }
static int group_any_mortg(int g) { int i; for (i = 0; i < 40; i++) if (board[i].group == g && own_idx[i] >= 0 && G.mortg[i]) return 1; return 0; }
int count_owned(int p) { int i, n = 0; for (i = 0; i < 40; i++) if (G.owner[i] == p) n++; return n; }

long rent_for(int sq, int dice) {
    const Square *s = &board[sq];
    int o = G.owner[sq];
    if (o < 0 || G.mortg[sq]) return 0;
    if (s->type == SQ_PROP) {
        if (G.houses[sq]) return s->rent[G.houses[sq]];
        return owns_group(o, s->group) ? s->rent[0] * 2 : s->rent[0];
    }
    if (s->type == SQ_STATION) { int n = owned_in_group(o, G_STATION); return 25 << (n - 1); }
    if (s->type == SQ_UTIL) return (long)dice * (owned_in_group(o, G_UTIL) == 2 ? 10 : 4);
    return 0;
}

long mortgage_value(int sq) { return board[sq].price / 2; }
long unmortgage_cost(int sq) { return board[sq].price / 2 + board[sq].price / 20; }

int can_build(int p, int sq) {
    const Square *s = &board[sq];
    if (s->type != SQ_PROP || G.owner[sq] != p || !owns_group(p, s->group)) return 0;
    if (group_any_mortg(s->group) || G.houses[sq] >= 5) return 0;
    if (G.houses[sq] > group_min(s->group)) return 0;          /* even building */
    return G.pl[p].money >= s->hcost;
}
int can_sell(int p, int sq) {
    const Square *s = &board[sq];
    if (s->type != SQ_PROP || G.owner[sq] != p || !G.houses[sq]) return 0;
    return G.houses[sq] >= group_max(s->group);
}
int can_mortgage(int p, int sq) {
    if (G.owner[sq] != p || G.mortg[sq]) return 0;
    if (board[sq].type == SQ_PROP && group_has_houses(board[sq].group)) return 0;
    return 1;
}
int can_unmortgage(int p, int sq) { return G.owner[sq] == p && G.mortg[sq] && G.pl[p].money >= unmortgage_cost(sq); }
void do_build(int sq) { G.pl[G.owner[sq]].money -= board[sq].hcost; G.houses[sq]++; house_pop(sq); }
void do_sell(int sq) { G.pl[G.owner[sq]].money += board[sq].hcost / 2; G.houses[sq]--; draw_square(sq); }
void do_mortgage(int sq) { G.pl[G.owner[sq]].money += mortgage_value(sq); G.mortg[sq] = 1; draw_square(sq); }
void do_unmortgage(int sq) { G.pl[G.owner[sq]].money -= unmortgage_cost(sq); G.mortg[sq] = 0; draw_square(sq); }

/* what selling every house and mortgaging everything would bring */
long liquid_value(int p) {
    int i;
    long v = 0;
    for (i = 0; i < 40; i++) if (G.owner[i] == p) {
        v += (long)G.houses[i] * (board[i].hcost / 2);
        if (!G.mortg[i]) v += mortgage_value(i);
    }
    return v;
}
long net_worth(int p) {
    int i;
    long v = G.pl[p].money;
    for (i = 0; i < 40; i++) if (G.owner[i] == p) {
        v += G.mortg[i] ? mortgage_value(i) : board[i].price;
        v += (long)G.houses[i] * board[i].hcost;
    }
    return v;
}
int active_players(void) { int p, n = 0; for (p = 0; p < 4; p++) if (G.pl[p].type != PT_NONE && !G.pl[p].bankrupt) n++; return n; }

void give_money(int p, long n) { G.pl[p].money += n; if (n > 0) coin_fly(-1, p); draw_player_box(p); }

/* ---------------- bankruptcy ---------------- */
static void bankrupt(int p, int cred) {
    char t[64];
    int i;
    Player *pl = &G.pl[p];
    for (i = 0; i < 40; i++) if (G.owner[i] == p && G.houses[i]) { pl->money += (long)G.houses[i] * (board[i].hcost / 2); G.houses[i] = 0; }
    if (cred >= 0) {
        sfmt(t, "%s IS BANKRUPT! EVERYTHING GOES TO %s.", player_name[p], player_name[cred]);
        G.pl[cred].money += pl->money > 0 ? pl->money : 0;
        G.pl[cred].jail_cards += pl->jail_cards;
        if (G.chance_out == p + 1) G.chance_out = cred + 1;
        if (G.chest_out == p + 1) G.chest_out = cred + 1;
        for (i = 0; i < 40; i++) if (G.owner[i] == p) G.owner[i] = cred;
    } else {
        sfmt(t, "%s IS BANKRUPT! THE BANK TAKES EVERYTHING.", player_name[p]);
        if (G.chance_out == p + 1) G.chance_out = 0;
        if (G.chest_out == p + 1) G.chest_out = 0;
        for (i = 0; i < 40; i++) if (G.owner[i] == p) { G.owner[i] = -1; G.mortg[i] = 0; }
    }
    pl->jail_cards = 0;
    pl->money = 0;
    pl->bankrupt = 1;
    pl->in_jail = 0;
    token_hide(p);
    camera_render();
    draw_panel();
    sfx(FX_JAIL);
    ui_message(t, any_human());
}

static void raise_funds(int p, long n) {
    if (G.pl[p].type == PT_HUMAN) {
        char t[64];
        sfmt(t, "%s NEEDS %l COINS! SELL HOUSES OR MORTGAGE.", player_name[p], n);
        ui_message(t, 1);
        manage_screen(p, n);
    } else ai_raise(p, n);
}

int pay(int p, long n, int cred) {
    if (n <= 0) return 1;
    if (G.pl[p].money < n) raise_funds(p, n);
    if (G.pl[p].money < n) { bankrupt(p, cred); return 0; }
    G.pl[p].money -= n;
    if (cred >= 0) G.pl[cred].money += n;
    coin_fly(p, cred);
    draw_player_box(p);
    if (cred >= 0) draw_player_box(cred);
    sfx(FX_PAY);
    return 1;
}

/* ---------------- dice + moving ---------------- */
static void roll_dice(int *a, int *b) {
    int i;
    sfx(FX_DICE);
    (void)i;
    *a = 1 + rndn(6); *b = 1 + rndn(6);
    if (dev_dice) { *a = *b = dev_dice; }
    camera_goto(G.pl[G.cur].pos, 1);
    dice_roll_anim(*a, *b);
    G.dice[0] = *a; G.dice[1] = *b;
    camera_render();
}

static void move_steps(int p, int n) {
    Player *pl = &G.pl[p];
    int passed = 0;
    while (n--) {
        int from = pl->pos;
        sfx(FX_STEP);
        camera_hop(p, from);
        pl->pos = (pl->pos + 1) % 40;
        if (pl->pos == 0) passed = 1;
    }
    camera_render();
    if (passed) {
        give_money(p, 200);
        sfx(FX_COIN);
    }
}

static void move_to(int p, int sq, int collect) {
    int n = (sq - G.pl[p].pos + 40) % 40;
    if (!collect) { G.pl[p].pos = sq; token_place(p, sq); return; }
    move_steps(p, n);
}

static void send_to_jail(int p) {
    Player *pl = &G.pl[p];
    pl->pos = 10; pl->in_jail = 1; pl->jail_turns = 0;
    camera_goto(10, 1);
    draw_player_box(p);
    sfx(FX_JAIL);
}

/* ---------------- buying + auctions ---------------- */
static void buy(int p, int sq) {
    G.pl[p].money -= board[sq].price;
    G.owner[sq] = p;
    coin_fly(p, -1);
    camera_goto(sq, 1);
    draw_player_box(p);
    sfx(FX_BUY);
}

void auction(int sq) {
    u8 out[4];
    int p, high = -1, turn = G.cur;
    long bid = 0;
    char t[64], nm[32];
    if (!G.auctions) return;
    memcpy(nm, board[sq].name, strlen(board[sq].name) + 1);
    str_upper(nm);
    for (p = 0; p < 4; p++) out[p] = G.pl[p].type == PT_NONE || G.pl[p].bankrupt;
    sfx(FX_AUCTION);
    for (;;) {
        int others = 0;
        for (p = 0; p < 4; p++) if (!out[p] && p != high) others++;
        if (!others) break;
        p = turn; turn = (turn + 1) % 4;
        if (out[p] || p == high) continue;
        if (G.pl[p].type == PT_HUMAN) {
            Button b[4] = { { 0, 0, 0, 0, "+10", 10, 1 }, { 0, 0, 0, 0, "+50", 50, 1 }, { 0, 0, 0, 0, "+100", 100, 1 }, { 0, 0, 0, 0, "PASS", 0, 1 } };
            int r;
            highlight_square(sq);
            centre_clear();
            draw_text_c(CX0 + CWID / 2, CY0 + 8, "AUCTION", C_RED, -1);
            ui_wrap(CY0 + 20, nm, C_DBLUE, 1);
            if (high >= 0) sfmt(t, "HIGHEST BID %l BY %s", bid, player_name[high]); else sfmt(t, "NO BIDS YET (VALUE %d)", board[sq].price);
            ui_wrap(CY0 + 34, t, C_BLACK, 1);
            sfmt(t, "%s, YOUR BID? CASH %l", player_name[p], G.pl[p].money);
            ui_wrap(CY0 + 46, t, C_BLACK, 2);
            b[0].on = G.pl[p].money >= bid + 10;
            b[1].on = G.pl[p].money >= bid + 50;
            b[2].on = G.pl[p].money >= bid + 100;
            ui_layout(b, 4, -1);
            r = ui_run(b, 4, 0, b[0].on ? 0 : 3);
            if (!r) out[p] = 1; else { bid += r; high = p; sfx(FX_AUCTION); }
        } else {
            long mx = ai_auction_max(p, sq), inc = bid + 50 <= mx - 50 ? 50 : 10;
            if (bid + inc <= mx && G.pl[p].money >= bid + inc) { bid += inc; high = p; sfmt(t, "AUCTION: %s BIDS %l", player_name[p], bid); }
            else { out[p] = 1; sfmt(t, "AUCTION: %s PASSES", player_name[p]); }
            ticker(t);
            ui_next_popup(52);
            centre_clear();
            draw_text_c(CX0 + CWID / 2, CY0 + 8, "AUCTION", C_RED, -1);
            ui_wrap(CY0 + 20, nm, C_DBLUE, 1);
            ui_wrap(CY0 + 34, t, C_BLACK, 1);
            ai_wait(any_human() ? 30 : 12);
        }
    }
    highlight_square(-1);
    if (high >= 0) {
        G.pl[high].money -= bid;
        G.owner[sq] = high;
        coin_fly(high, -1);
        camera_goto(sq, 1);
        draw_player_box(high);
        sfx(FX_BUY);
        sfmt(t, "%s WINS THE AUCTION FOR %l COINS!", player_name[high], bid);
    } else sfmt(t, "NOBODY BID. IT STAYS WITH THE BANK.");
    ui_message(t, any_human() && G.pl[G.cur].type == PT_HUMAN);
}

static void offer_buy(int p, int sq) {
    long price = board[sq].price;
    char t[64];
    if (G.pl[p].type == PT_HUMAN) {
        Button b[3] = { { 0, 0, 0, 0, "BUY", 0, 1 }, { 0, 0, 0, 0, "AUCTION", 1, 1 }, { 0, 0, 0, 0, "MANAGE", 2, 1 } };
        for (;;) {
            int r;
            ui_head();
            show_card(sq, 1);
            b[0].on = G.pl[p].money >= price;
            b[1].label = G.auctions ? "AUCTION" : "PASS";
            ui_layout(b, 3, -1);
            r = ui_run(b, 3, 0, 0);
            if (r == 0) { buy(p, sq); return; }
            if (r == 1) { auction(sq); return; }
            manage_screen(p, 0);
        }
    } else {
        if (G.pl[p].money >= price && ai_buy(p, sq)) {
            buy(p, sq);
            sfmt(t, "%s BUYS %s FOR %l.", player_name[p], board[sq].name, price);
            ui_message(t, 0);
        } else {
            sfmt(t, "%s DOES NOT BUY %s.", player_name[p], board[sq].name);
            ui_message(t, 0);
            auction(sq);
        }
    }
}

/* ---------------- cards ---------------- */
static void apply_card(int p, const Card *c, int deck) {
    Player *pl = &G.pl[p];
    int i, n;
    long sum;
    switch (c->type) {
    case CD_COLLECT: give_money(p, c->a); sfx(FX_COIN); break;
    case CD_PAY: pay(p, c->a, -1); break;
    case CD_MOVE: move_to(p, c->a, 1); break;
    case CD_BACK: pl->pos = (pl->pos + 37) % 40; token_place(p, pl->pos); break;
    case CD_JAIL: send_to_jail(p); break;
    case CD_JAILFREE:
        pl->jail_cards++;
        if (deck) G.chest_out = p + 1; else G.chance_out = p + 1;
        draw_player_box(p);
        break;
    case CD_AGAIN: roll_again = 1; break;
    case CD_SKIP: pl->skip_turn = 1; draw_player_box(p); break;
    case CD_REPAIRS:
        sum = 0;
        for (i = 0; i < 40; i++) if (G.owner[i] == p) sum += G.houses[i] == 5 ? c->b : (long)G.houses[i] * c->a;
        if (sum) pay(p, sum, -1);
        else ui_message("NO HOUSES, NOTHING TO PAY!", pl->type == PT_HUMAN);
        break;
    case CD_FROMEACH:
        for (n = 0; n < 4; n++) if (n != p && G.pl[n].type != PT_NONE && !G.pl[n].bankrupt) pay(n, c->a, p);
        sfx(FX_COIN);
        break;
    }
}

static int land(int p, int dsum);

static int card_f, card_deck;
static void render_card(void) {
    static const u8 ws[12] = { 140, 120, 90, 56, 24, 6, 6, 24, 56, 90, 120, 140 };
    int cx = CX0 + CWID / 2, y0 = CY0 + 6, h = 66, w = ws[card_f];
    int back = card_deck ? C_ORANGE : C_PBLUE;
    fill_rect(CX0 + 6, y0 - 2, CWID - 12, h + 6, C_CREAM);
    fill_rect(cx - w + 3, y0 + 3, w * 2, h, C_DKBR);
    fill_rect(cx - w, y0, w * 2, h, C_BLACK);
    if (card_f < 6) {
        fill_rect(cx - w + 1, y0 + 1, w * 2 - 2, h - 2, back);
        if (w > 20) dither_rect(cx - w + 4, y0 + 4, w * 2 - 8, h - 8, back, card_deck ? C_DKRED : C_DKBLUE);
    } else fill_rect(cx - w + 1, y0 + 1, w * 2 - 2, h - 2, C_WHITE);
}
static void draw_card(int p, int deck) {
    u8 *d = deck ? G.chest : G.chance;
    u8 *idx = deck ? &G.chest_i : &G.chance_i;
    const Card *cards = deck ? chest_cards : chance_cards;
    u8 out = deck ? G.chest_out : G.chance_out;
    const Card *c;
    int k, pos = G.pl[p].pos;
    for (;;) {
        k = d[*idx];
        *idx = (*idx + 1) & 15;
        c = &cards[k];
        if (c->type == CD_JAILFREE && out) continue;
        break;
    }
    sfx(FX_CARD);
    ticker(deck ? "STRONKIE CHEST CARD..." : "CHANCE CARD...");
    popup_open(CHT);
    card_deck = deck;
    anim_begin();
    for (card_f = 0; card_f < 12; card_f++) anim_frame(render_card);
    anim_end();
    {
        int cx = CX0 + CWID / 2, y0 = CY0 + 6, w = 140;
        int back = deck ? C_ORANGE : C_PBLUE;
        fill_rect(cx - w + 1, y0 + 1, w * 2 - 2, 12, back);
        draw_text_c(cx, y0 + 3, deck ? "STRONKIE CHEST" : "CHANCE", C_WHITE, -1);
        if (!deck) { draw_text(cx - w + 4, y0 + 3, "?", C_WHITE, -1); draw_text(cx + w - 12, y0 + 3, "?", C_WHITE, -1); }
        else { draw_token_icon(cx - w + 3, y0 + 1, 0, C_LBLUE); draw_token_icon(cx + w - 15, y0 + 1, 0, C_LBLUE); }
        wrap_cols = 32;
        ui_wrap(y0 + 20, c->text, C_BLACK, 4);
        wrap_cols = 36;
        ticker(c->text);
    }
    if (G.pl[p].type == PT_HUMAN) {
        Button ok = { 0, 0, 0, 0, "OK", 0, 1 };
        ui_layout(&ok, 1, -1);
        ui_run(&ok, 1, 0, 0);
    } else ai_wait(any_human() ? 90 : 45);
    popup_close();
    apply_card(p, c, deck);
    /* moved by the card: deal with the new square */
    if (!G.pl[p].bankrupt && !G.pl[p].in_jail && G.pl[p].pos != pos) land(p, G.dice[0] + G.dice[1]);
}

/* ---------------- landing ---------------- */
static int land(int p, int dsum) {
    int sq = G.pl[p].pos, o;
    const Square *s = &board[sq];
    char t[80];
    switch (s->type) {
    case SQ_PROP: case SQ_STATION: case SQ_UTIL:
        o = G.owner[sq];
        if (o < 0) offer_buy(p, sq);
        else if (o != p) {
            long r = rent_for(sq, dsum);
            if (G.mortg[sq]) { sfmt(t, "%s IS MORTGAGED. NO RENT!", s->name); ui_message(t, 0); }
            else {
                sfmt(t, "%s OWNS %s. %s PAYS %l RENT.", player_name[o], s->name, player_name[p], r);
                ui_message(t, G.pl[p].type == PT_HUMAN);
                pay(p, r, o);
            }
        }
        break;
    case SQ_TAX:
        sfmt(t, "%s! %s PAYS %d COINS.", s->name, player_name[p], s->price);
        ui_message(t, G.pl[p].type == PT_HUMAN);
        pay(p, s->price, -1);
        break;
    case SQ_CHANCE: draw_card(p, 0); break;
    case SQ_CHEST: draw_card(p, 1); break;
    case SQ_GOTOJAIL:
        sfmt(t, "BUSTED BY THE GHOST ZAPPERS! %s GOES TO GHOST TRAP JAIL.", player_name[p]);
        send_to_jail(p);
        ui_message(t, G.pl[p].type == PT_HUMAN);
        break;
    case SQ_FREE:
        ui_message("SPOOK CITY FREE PARKING. TAKE A REST!", 0);
        break;
    default: break;
    }
    return 0;
}

/* ---------------- jail ---------------- */
static void use_jail_card(int p) {
    G.pl[p].jail_cards--;
    if (G.chance_out == p + 1) G.chance_out = 0;
    else if (G.chest_out == p + 1) G.chest_out = 0;
    G.pl[p].in_jail = 0;
}

/* 0 = stays in jail, 1 = free before rolling, 2 = rolled out and moved */
static int jail_phase(int p) {
    Player *pl = &G.pl[p];
    int a, b, choice;
    char t[64];
    pl->jail_turns++;
    if (pl->type == PT_HUMAN) {
        Button bt[3] = { { 0, 0, 0, 0, "PAY 50", 0, 1 }, { 0, 0, 0, 0, "CARD", 1, 1 }, { 0, 0, 0, 0, "ROLL", 2, 1 } };
        bt[0].on = pl->money >= 50;
        bt[1].on = pl->jail_cards > 0;
        sfmt(t, "%s IS IN GHOST TRAP JAIL (TRY %d OF 3). PAY 50, USE A CARD OR ROLL DOUBLES.", player_name[p], pl->jail_turns);
        ui_head();
        ui_wrap(CY0 + 34, t, C_BLACK, 7);
        ui_layout(bt, 3, -1);
        choice = ui_run(bt, 3, 0, 2);
    } else {
        int wants = ai_jail_pay(p);
        choice = (wants && pl->jail_cards) ? 1 : (wants && pl->money >= 50 + 100) ? 0 : 2;
    }
    if (choice == 0) {
        if (!pay(p, 50, -1)) return 0;
        pl->in_jail = 0;
        sfmt(t, "%s PAYS 50 AND LEAVES JAIL.", player_name[p]);
        ui_message(t, 0);
        token_place(p, 10);
        return 1;
    }
    if (choice == 1) {
        use_jail_card(p);
        sfmt(t, "%s USES THE GET OUT OF JAIL FREE CARD.", player_name[p]);
        ui_message(t, 0);
        token_place(p, 10);
        draw_player_box(p);
        return 1;
    }
    roll_dice(&a, &b);
    if (a == b) {
        pl->in_jail = 0;
        sfmt(t, "DOUBLES! %s ESCAPES THE GHOST TRAP.", player_name[p]);
        ui_message(t, 0);
    } else if (pl->jail_turns >= 3) {
        sfmt(t, "THIRD TRY FAILED. %s MUST PAY 50.", player_name[p]);
        ui_message(t, pl->type == PT_HUMAN);
        if (!pay(p, 50, -1)) return 0;
        pl->in_jail = 0;
    } else {
        sfmt(t, "NO DOUBLES. %s STAYS IN JAIL.", player_name[p]);
        ui_message(t, pl->type == PT_HUMAN);
        draw_player_box(p);
        return 0;
    }
    draw_player_box(p);
    token_place(p, 10);
    move_steps(p, a + b);
    land(p, a + b);
    return 2;
}

/* ---------------- the turn ---------------- */
int save_game(void);

static void human_menu(int p, int before_roll) {
    Button b[5] = { { 0, 0, 0, 0, "ROLL", 0, 1 }, { 0, 0, 0, 0, "MANAGE", 1, 1 }, { 0, 0, 0, 0, "TRADE", 2, 1 }, { 0, 0, 0, 0, "BOARD", 4, 1 }, { 0, 0, 0, 0, "SAVE", 3, 1 } };
    char t[64];
    int r, nb = 5, sq;
    if (!before_roll) { b[0].label = "END TURN"; nb = 4; }
    if (before_roll == 3) b[0].label = "JAIL";
#ifdef DEMO
    if (before_roll) nb = 4;
#endif
    for (;;) {
        sq = G.pl[p].pos;
        can_save = before_roll >= 2;
        b[4].on = before_roll >= 2;
        camera_goto(sq, 1);
        ui_next_popup(60);
        ui_head();
        sfmt(t, before_roll == 3 ? "%s IS IN JAIL!" : before_roll ? "%s: ROLL THE DICE!" : "%s: ANYTHING ELSE?", player_name[p]);
        draw_text_c(CX0 + CWID / 2, CY0 + 20, t, C_BLACK, -1);
        if (own_idx[sq] >= 0) {
            int o = G.owner[sq];
            if (o < 0) sfmt(t, "%s - FOR SALE %d", board[sq].name, board[sq].price);
            else sfmt(t, "%s - %s", board[sq].name, o == p ? "YOURS" : player_name[o]);
        } else sfmt(t, "ON %s", board[sq].name);
        str_upper(t);
        draw_mini(CX0 + CWID / 2 - strlen(t) * 2, CY0 + 30, t, C_DKBR);
        ui_layout(b, nb, -1);
        r = ui_run(b, nb, UI_BOARD, 0);
        can_save = 0;
        if (r == 0) { popup_close(); return; }
        if (r == 1) manage_screen(p, 0);
        else if (r == 2) trade_screen(p);
        else if (r == 3) save_game();
        else if (r == 4) { popup_close(); view_peek(); }
        else if (r >= 100) {
            Button ok = { 0, 0, 0, 0, "OK", 0, 1 };
            highlight_square(r - 100);
            ui_head();
            show_card(r - 100, 1);
            ui_layout(&ok, 1, -1);
            ui_run(&ok, 1, 0, 0);
            highlight_square(-1);
        }
    }
}

static void play_turn(int p) {
    Player *pl = &G.pl[p];
    int doubles = 0, a, b, first = 1;
    char t[64];
    G.cur = p;
    draw_panel();
    camera_goto(pl->pos, 1);
    if (pl->skip_turn) {
        pl->skip_turn = 0;
        sfmt(t, "ROBOT UPRISING! %s LOSES THIS TURN.", player_name[p]);
        ui_message(t, pl->type == PT_HUMAN);
        draw_player_box(p);
        return;
    }
    if (pl->in_jail) {
        int r = 0;
        if (pl->type == PT_HUMAN) human_menu(p, 3);
        else ai_manage(p);
        if (pl->in_jail) r = jail_phase(p); else r = 1;
        if (pl->bankrupt) return;
        if (r != 1) {
            if (pl->type == PT_HUMAN && !pl->bankrupt) human_menu(p, 0); else if (!pl->bankrupt) ai_manage(p);
            return;
        }
        first = 0;
    }
    for (;;) {
        if (pl->type == PT_HUMAN) human_menu(p, first ? 2 : 1);
        else {
            ai_manage(p);
            if (pl->type == PT_NORMAL) ai_try_trade(p);
            sfmt(t, "%s ROLLS THE DICE...", player_name[p]);
            ui_message(t, 0);
        }
        first = 0;
        roll_dice(&a, &b);
        if (a == b && ++doubles == 3) {
            sfmt(t, "THREE DOUBLES IN A ROW! %s GOES TO GHOST TRAP JAIL.", player_name[p]);
            send_to_jail(p);
            ui_message(t, pl->type == PT_HUMAN);
            break;
        }
        move_steps(p, a + b);
        land(p, a + b);
        if (pl->bankrupt || pl->in_jail || game_over) break;
        if (roll_again) { roll_again = 0; continue; }
        if (a == b) {
            sfmt(t, "DOUBLES! %s ROLLS AGAIN.", player_name[p]);
            ui_message(t, 0);
            continue;
        }
        break;
    }
    roll_again = 0;
    if (pl->bankrupt) return;
    if (pl->type == PT_HUMAN) human_menu(p, 0);
    else ai_manage(p);
}

/* ---------------- dev mode keys ---------------- */
void dev_key(int k) {
    int p = G.cur, sq = G.pl[p].pos, i;
    if (k == K_F1) { give_money(p, 500); sfx(FX_COIN); }
    else if (k == K_F2) { dev_dice = (dev_dice + 1) % 7; sfx(FX_CLICK); }
    else if (k == K_F3) { if (own_idx[sq] >= 0 && G.owner[sq] < 0) { G.owner[sq] = p; draw_square(sq); draw_player_box(p); sfx(FX_BUY); } }
    else if (k == K_F4) { for (i = 0; i < 4; i++) if (i != p && G.pl[i].type != PT_NONE) { G.pl[i].bankrupt = 1; token_hide(i); } game_over = 1; draw_panel(); }
    draw_timer();
}

/* ---------------- frame hook: the 30 minute timer ---------------- */
static long last_sec = -1;
u8 paused;
void frame_hook(void) {
    if (in_game && !paused) hud_tick();
    if (!in_game || paused || !G.timer_on) return;
    if (G.timer_frames > 0) G.timer_frames--;
    if (G.timer_frames / 50 != last_sec && surf == &scr_game) { last_sec = G.timer_frames / 50; draw_timer(); }
}

/* ---------------- start / end ---------------- */
void new_game(void) {
    int i, n = 0;
    long start = G.fast ? 2250 : 1500;
    for (i = 0; i < 40; i++) { G.owner[i] = -1; G.houses[i] = 0; G.mortg[i] = 0; }
    for (i = 0; i < 4; i++) {
        Player *pl = &G.pl[i];
        pl->pos = 0; pl->in_jail = 0; pl->jail_turns = 0; pl->jail_cards = 0; pl->bankrupt = 0; pl->skip_turn = 0;
        pl->money = pl->type == PT_NONE ? 0 : start;
        pl->last_offer_round = -10;
        if (pl->type != PT_NONE) n++;
    }
    G.nplayers = n;
    shuffle(G.chance); shuffle(G.chest);
    G.chance_i = G.chest_i = 0; G.chance_out = G.chest_out = 0;
    G.round = 1;
    G.auctions = !G.fast;
    G.timer_frames = 30L * 60 * 50;
    G.dice[0] = G.dice[1] = 0;
    G.cur = 0;
    while (G.pl[G.cur].type == PT_NONE) G.cur++;
}

static void winner_screen(void) {
    int p, best = -1, y;
    long bw = -1;
    char t[48];
    for (p = 0; p < 4; p++) if (G.pl[p].type != PT_NONE && !G.pl[p].bankrupt && net_worth(p) > bw) { bw = net_worth(p); best = p; }
    music_stop();
    sfx(FX_WIN);
    ui_next_popup(178);
    centre_clear();
    draw_big(CX0 + 34, CY0 + 10, "WINNER!", C_GOLD, C_BLACK);
    if (best >= 0) {
        draw_token2x(144, CY0 + 30, G.pl[best].token, player_col[best]);
        sfmt(t, "%s WINS STRONKIE-OPOLY!", player_name[best]);
        ui_wrap(CY0 + 64, t, C_BLACK, 2);
    }
    y = CY0 + 88;
    draw_text_c(CX0 + CWID / 2, y, "NET WORTH", C_DBLUE, -1); y += 10;
    for (p = 0; p < 4; p++) if (G.pl[p].type != PT_NONE) {
        if (G.pl[p].bankrupt) sfmt(t, "%s  BANKRUPT", player_name[p]);
        else sfmt(t, "%s  %l", player_name[p], net_worth(p));
        draw_text_c(CX0 + CWID / 2, y, t, C_BLACK, -1); y += 10;
    }
    {
        Button ok = { 0, 0, 0, 0, "TITLE", 0, 1 };
        ui_layout(&ok, 1, -1);
        ui_run(&ok, 1, 0, 0);
    }
}

#ifdef DEMO
static void demo_end(void) {
    ui_next_popup(178);
    centre_clear();
    draw_big(CX0 + 58, CY0 + 8, "DEMO", C_RED, C_BLACK);
    ui_wrap(CY0 + 30, "THANKS FOR PLAYING THE STRONKIE-OPOLY DEMO! THE FULL GAME HAS: 1-4 PLAYERS, NO ROUND LIMIT, SAVE TO FLOPPY, FAST MODE + 30 MIN TIMER, AUCTIONS AND TRADING WITH 3 RIVALS.", C_BLACK, 12);
    {
        Button ok = { 0, 0, 0, 0, "TITLE", 0, 1 };
        ui_layout(&ok, 1, -1);
        ui_run(&ok, 1, 0, 0);
    }
}
#define DEMO_ROUNDS 15
#endif

void game_main(int loaded) {
    int p;
    in_game = 1; paused = 0; game_over = 0; roll_again = 0; dev_dice = 0;
    last_sec = -1;
    show_game_screen();
    set_palette_game();
    view_mode = 0;
    camera_goto(G.pl[G.cur].pos, 0);
    camera_render();
    draw_panel();
    token_place_all();
    pointer_show(1);
    music_play(1);
#ifdef BENCH
    { extern void run_bench(void); run_bench(); }
#endif
    if (!loaded) ui_message("WELCOME TO STRONKIE-OPOLY! FIRST TO BANKRUPT EVERYONE ELSE WINS.", 0);
    for (;;) {
        p = G.cur;
        if (G.pl[p].type != PT_NONE && !G.pl[p].bankrupt) play_turn(p);
        if (active_players() <= 1 || game_over) break;
        if (G.timer_on && G.timer_frames <= 0) {
            ui_message("TIME IS UP! THE RICHEST PLAYER WINS.", any_human());
            break;
        }
        do {
            G.cur = (G.cur + 1) % 4;
            if (G.cur == 0) G.round++;
        } while (G.pl[G.cur].type == PT_NONE || G.pl[G.cur].bankrupt);
        draw_timer();
#ifdef DEMO
        if (G.round > DEMO_ROUNDS) { in_game = 0; demo_end(); return; }
#endif
    }
    winner_screen();
    in_game = 0;
}
