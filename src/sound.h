#ifndef SOUND_H
#define SOUND_H
enum { FX_CLICK, FX_STEP, FX_COIN, FX_BUY, FX_PAY, FX_JAIL, FX_CARD, FX_ERROR, FX_DICE, FX_BUILD, FX_WIN, FX_AUCTION };
extern unsigned char music_on, sfx_on;
void music_play(int song);
void music_stop(void);
void sfx(int id);
void sound_tick(void);
void sound_off(void);
#endif
