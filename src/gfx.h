#ifndef GFX_H
#define GFX_H
void fill_rect(int x, int y, int w, int h, int col);
void xor_rect(int x, int y, int w, int h, int mask);
void frame_rect(int x, int y, int w, int h, int col);
void xor_frame(int x, int y, int w, int h, int mask, int t);
void put_pixel(int x, int y, int col);
void draw_char(int x, int y, int c, int fg, int bg);
void draw_text(int x, int y, const char *s, int fg, int bg);
void draw_text_c(int cx, int y, const char *s, int fg, int bg);
void draw_text_shadow(int x, int y, const char *s, int fg, int sh);
void draw_big(int x, int y, const char *s, int fg, int sh);
void draw_mini(int x, int y, const char *s, int fg);
void draw_mini_c(int cx, int y, const char *s, int fg);
void draw_token_icon(int x, int y, int token, int body);
void draw_button(int x, int y, int w, int h, const char *label, int state);
void copy_img(const unsigned char *src, int src_w, int src_h, int sx, int sy, int dx, int dy, int w, int h);
void draw_token_big(int x, int y, int token, int body, int scale);
void fast_copy40(const void *src, void *dst, long srcstride, long rows);
void fast_fill40(void *dst, long rows, unsigned long val);
/* "Stronkie's Opoly" in the game font (lowercase letters are codes 128..153) */
#define GAME_NAME "S\x93\x91\x8e\x8d\x8a\x88\x84'\x92 O\x8f\x8e\x8b\x98"
void put_mask(int x, int y, const unsigned char *m, int wbytes, int h, int col);
void dither_rect(int x, int y, int w, int h, int c1, int c2);
void bevel(int x, int y, int w, int h, int face, int light, int dark);
char *sfmt(char *buf, const char *f, ...);
void str_upper(char *s);

/* game screen colours */
#define C_BLACK 0
#define C_WHITE 1
#define C_MINT 2
#define C_GREY 3
#define C_BROWN 4
#define C_LBLUE 5
#define C_PINK 6
#define C_ORANGE 7
#define C_RED 8
#define C_YELLOW 9
#define C_GREEN 10
#define C_DBLUE 11
#define C_SLATE 12
#define C_GOLD 13
#define C_WOOD 14
#define C_PBLUE 15
#define C_DWOOD 16
#define C_PYEL 19
#define C_PRED 23
#define C_LBLU2 26
#define C_DKBR 17
#define C_CREAM 18
#define C_MSHADE 20
#define C_DKRED 21
#define C_LWOOD 24
#define C_DKBLUE 25
#define C_DSLATE 28
#define C_DKGRN 29
#define C_LGRN 30
#endif
