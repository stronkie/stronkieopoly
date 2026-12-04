#ifndef V3GFX_H
#define V3GFX_H
extern const unsigned char strip_img[147200];
#define TILE_W 64
#define TILE_H 80
#define STRIP_ROWB 368
#define STRIP_PLANE (STRIP_ROWB * 80L)
extern const unsigned char pic_img[76800];
#define PIC_W 64
#define PIC_H 48
#define PIC_BYTES (8 * 48 * 5)
extern const unsigned char over_img[36800];
#define OVER_W 320
#define OVER_H 184
extern const short over_pos[80];
#endif
