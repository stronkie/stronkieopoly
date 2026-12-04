/* Stronkie's Opoly - hardware layer
   Created By Mark Stronks, Stronkie Soft (c) 2026 */
#ifndef HW_H
#define HW_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed char s8;
typedef short s16;
typedef long s32;

#define CUSTOMW(o) (*(volatile u16 *)(0xdff000 + (o)))
#define CUSTOML(o) (*(volatile u32 *)(0xdff000 + (o)))
#define CIAA_PRA (*(volatile u8 *)0xbfe001)
#define CIAA_TODLO (*(volatile u8 *)0xbfe801)
#define CIAA_SDR (*(volatile u8 *)0xbfec01)
#define CIAA_ICR (*(volatile u8 *)0xbfed01)
#define CIAA_CRA (*(volatile u8 *)0xbfee01)

#define SCR_W 320
#define SCR_H 256
#define ROWB 40
#define PLANE (ROWB * SCR_H)

/* raw key codes */
#define K_ESC 0x45
#define K_SPACE 0x40
#define K_RETURN 0x44
#define K_ENTER 0x43
#define K_UP 0x4c
#define K_DOWN 0x4d
#define K_RIGHT 0x4e
#define K_LEFT 0x4f
#define K_F1 0x50
#define K_F2 0x51
#define K_F3 0x52
#define K_F4 0x53
#define K_P 0x19
#define K_M 0x37
#define K_S 0x21
#define K_D 0x22
#define K_CTRL 0x63
#define K_LALT 0x64
#define K_RALT 0x65
#define K_Y 0x15
#define K_N 0x36
#define K_B 0x35

/* surfaces */
typedef struct { u8 *pl[5]; short np; } Surface;
extern Surface scr_game, scr_title, scr_back, *surf;
void view_show(int back);

/* input state (updated by frame()) */
extern short MouseX, MouseY;          /* pointer position (game screen) */
extern u8 mouse_moved;
extern u8 lmb, lmb_hit, rmb_hit, fire, fire_hit;
extern s8 joy_dx, joy_dy;             /* -1/0/1, with key repeat: joy_tap_x/y */
extern s8 joy_tap_x, joy_tap_y;
extern u8 keydown[128];
extern u32 FrameCount;

extern u8 is_whdload;

int sys_takeover(void);
void sys_release(void);
void sys_shutdown(void);

void show_game_screen(void);
void show_title_screen(void);
void set_palette_game(void);

void wait_frame(void);
int get_key(void);                   /* raw key or -1 */
void flush_input(void);

void sprite_pos(int spr, int x, int y);   /* y < -50 = hidden */
void sprite_set_token(int spr, int token);
void pointer_show(int on);
void sprite_set_gfx(int spr, const u16 *g);

/* files (save game) */
int file_save(const char *name, const void *data, long len);
long file_load(const char *name, void *data, long len);

/* random */
u16 rnd(void);
int rndn(int n);
void rnd_seed(u32 s);

/* misc */
void *memset(void *d, int c, unsigned long n);
void *memcpy(void *d, const void *s, unsigned long n);
int strlen(const char *s);
void quit_now(int rc);
int setjmp(long *buf);
void longjmp(long *buf, int v);

#endif
