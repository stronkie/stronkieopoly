/* Stronkie's Opoly - computer players: EASY and NORMAL
   Created By Mark Stronks, Stronkie Soft (c) 2026
   EASY: buys a lot, keeps little cash, builds now and then, never offers trades
         and is easy to talk into a deal.
   NORMAL: keeps a cash reserve that grows with the danger on the board, goes for
         complete colour sets (and blocks others), builds evenly on the best sets,
         pays out of jail early but stays in late, offers trades to finish a set,
         and only accepts trades that are good for it. */
#include "game.h"
#include "gfx.h"
#include "sound.h"

extern const s8 own_idx[40];
extern const u8 own_sq[28];
static const u8 build_order[8] = { 3, 4, 2, 5, 1, 6, 7, 0 };   /* orange, red, pink ... */

static int in_group_owned(int p, int g) {
    int i, n = 0;
    for (i = 0; i < 40; i++) if (board[i].group == g && own_idx[i] >= 0 && G.owner[i] == p) n++;
    return n;
}
static int bank_count(void) { int i, n = 0; for (i = 0; i < 40; i++) if (own_idx[i] >= 0 && G.owner[i] < 0) n++; return n; }

static long reserve(int p) {
    int i;
    long danger = 0;
    if (G.pl[p].type == PT_EASY) return 60;
    for (i = 0; i < 40; i++) if (G.owner[i] >= 0 && G.owner[i] != p) {
        long r = rent_for(i, 7);
        if (r > danger) danger = r;
    }
    danger = 120 + danger / 2;
    return danger > 450 ? 450 : danger;
}

/* how much a square is worth to player p (sets count extra) */
long prop_value_for(int p, int sq) {
    const Square *s = &board[sq];
    long v = s->price;
    int g = s->group, mine = in_group_owned(p, g), cnt = group_count(g), o;
    if (G.owner[sq] == p) mine--;                   /* value of having it vs not */
    if (g < 8) {
        if (mine == cnt - 1) v = v * 5 / 2;         /* completes a set */
        else if (mine > 0) v = v * 3 / 2;
        for (o = 0; o < 4; o++) if (o != p && in_group_owned(o, g) == cnt - 1 && G.owner[sq] != o) v = v * 8 / 5;  /* blocks */
    } else if (mine > 0) v = v * 3 / 2;
    return v;
}

int ai_buy(int p, int sq) {
    long left = G.pl[p].money - board[sq].price;
    long v = prop_value_for(p, sq);
    if (G.pl[p].type == PT_EASY) return left >= 40 && rndn(10) < 8;
    if (v >= board[sq].price * 2) return left >= 20;
    if (v > board[sq].price) return left >= 70;
    return left >= reserve(p);
}

long ai_auction_max(int p, int sq) {
    long m, v = prop_value_for(p, sq);
    if (G.pl[p].type == PT_EASY) m = board[sq].price * 8 / 10 + rndn(30);
    else { m = board[sq].price * 11 / 10; if (v > m) m = v; }
    if (m > G.pl[p].money - (G.pl[p].type == PT_EASY ? 30 : 80)) m = G.pl[p].money - (G.pl[p].type == PT_EASY ? 30 : 80);
    return m;
}

int ai_jail_pay(int p) {
    if (G.pl[p].type == PT_EASY) return G.pl[p].money > 220;
    return bank_count() > 6;                         /* early: get out and buy; late: sit safe */
}

void ai_manage(int p) {
    Player *pl = &G.pl[p];
    long res = reserve(p);
    int i, k, built = 0, unm = 0;
    char t[64];
    /* unmortgage, sets first */
    for (k = 0; k < 2; k++)
        for (i = 0; i < 40; i++)
            if (G.owner[i] == p && G.mortg[i] && (k || (board[i].group < 8 && owns_group(p, board[i].group))) &&
                pl->money - unmortgage_cost(i) >= res + 100) { do_unmortgage(i); unm++; }
    /* build evenly */
    for (k = 0; k < 8; k++) {
        int g = build_order[k], again = 1;
        if (!owns_group(p, g)) continue;
        while (again) {
            int best = -1;
            again = 0;
            for (i = 0; i < 40; i++)
                if (board[i].group == g && board[i].type == SQ_PROP && can_build(p, i) && (best < 0 || G.houses[i] < G.houses[best])) best = i;
            if (best >= 0 && pl->money - board[best].hcost >= (pl->type == PT_EASY ? res * 2 : res)) {
                if (pl->type == PT_EASY && rndn(3) == 0) break;
                do_build(best); built++; again = 1;
                if (built >= 12) break;
            }
        }
    }
    if (built || unm) {
        draw_player_box(p);
        if (built) { sfx(FX_BUILD); sfmt(t, "%s builds %d house%s.", player_name[p], built, built > 1 ? "S" : ""); }
        else sfmt(t, "%s pays off %d mortgage%s.", player_name[p], unm, unm > 1 ? "S" : "");
        ui_message(t, 0);
    }
}

void ai_raise(int p, long need) {
    Player *pl = &G.pl[p];
    int i, guard = 200, done = 0;
    char t[64];
    while (pl->money < need && guard--) {
        int best = -1;
        /* 1: mortgage something that is not part of a complete set, cheapest first */
        for (i = 0; i < 40; i++)
            if (can_mortgage(p, i) && !(board[i].group < 8 && owns_group(p, board[i].group)) && (best < 0 || board[i].price < board[best].price)) best = i;
        if (best >= 0) { do_mortgage(best); done++; continue; }
        /* 2: sell houses (evenly), cheapest group first */
        for (i = 0; i < 40; i++)
            if (can_sell(p, i) && (best < 0 || board[i].hcost < board[best].hcost)) best = i;
        if (best >= 0) { do_sell(best); done++; continue; }
        /* 3: mortgage the rest */
        for (i = 0; i < 40; i++)
            if (can_mortgage(p, i) && (best < 0 || board[i].price < board[best].price)) best = i;
        if (best >= 0) { do_mortgage(best); done++; continue; }
        break;
    }
    if (done) {
        draw_player_box(p);
        sfmt(t, "%s sells and mortgages to raise cash.", player_name[p]);
        ui_message(t, 0);
    }
}

/* to = the AI asked; from gives "give", gets "get"; money > 0: from pays to */
int ai_accept_trade(int to, int from, u32 give, u32 get, long money) {
    long gain = money, loss = 0;
    int i, completes = 0;
    s8 save[40];
    if (G.pl[to].money + money < 0) return 0;
    for (i = 0; i < 28; i++) {
        if (give & (1UL << i)) gain += prop_value_for(to, own_sq[i]);
        if (get & (1UL << i)) loss += prop_value_for(to, own_sq[i]) + (G.mortg[own_sq[i]] ? 0 : 0);
    }
    /* would "from" finish a colour set with it? */
    memcpy(save, G.owner, 40);
    for (i = 0; i < 28; i++) { if (give & (1UL << i)) G.owner[own_sq[i]] = to; if (get & (1UL << i)) G.owner[own_sq[i]] = from; }
    for (i = 0; i < 8; i++) if (owns_group(from, i)) {
        int had;
        s8 now[40];
        memcpy(now, G.owner, 40);
        memcpy(G.owner, save, 40);
        had = owns_group(from, i);
        memcpy(G.owner, now, 40);
        if (!had) completes++;
    }
    memcpy(G.owner, save, 40);
    if (G.pl[to].type == PT_EASY) {
        loss += completes * 150;
        return gain + rndn(60) >= loss;
    }
    loss += completes * 400;
    if (G.pl[to].money + money < 50) return 0;
    return gain >= loss + loss / 10 + 20;
}

void ai_try_trade(int p) {
    int g, i, o;
    if (G.round - G.pl[p].last_offer_round < 3 || rndn(3)) return;
    for (g = 0; g < 8; g++) {
        int cnt = group_count(g);
        if (in_group_owned(p, g) != cnt - 1) continue;
        for (i = 0; i < 40; i++) {
            if (board[i].group != g || own_idx[i] < 0) continue;
            o = G.owner[i];
            if (o < 0 || o == p || G.pl[o].bankrupt || group_has_houses(g)) continue;
            {
                long offer = board[i].price * 2 + rndn(4) * 25;
                if (G.pl[p].money - offer < reserve(p)) offer = G.pl[p].money - reserve(p);
                if (offer < board[i].price) return;
                G.pl[p].last_offer_round = G.round;
                {
                    char t[64];
                    sfmt(t, "%s wants to trade with %s.", player_name[p], player_name[o]);
                    ui_message(t, 0);
                }
                trade_offer_to(p, o, 0, 1UL << own_idx[i], offer);
                return;
            }
        }
    }
}
