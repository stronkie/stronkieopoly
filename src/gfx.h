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
#endif
