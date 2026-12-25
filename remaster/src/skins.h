/* skins.h — which cars are one car in several colours, and the Panda's two. The game's data say it: the four Focus, the
 * four Lancer and the two Integrale drive and measure the same (one base model); the Panda only borrows the Mini's
 * number. Its yellow is not another car: other colour tables in the same file. */
#pragma once
#include "records.h"
#define PANDA 14
s32 same_car(s32 a, s32 b);
CarRec *rec_best(s32 track, s32 car);        /* the best lap of a car in any of its colours */
s32 skin_of(const u8 *key);                  /* 1 = this driver's Panda is the yellow one */
void skin_set(const u8 *key, s32 yellow);
extern u32 music_goes_on;                     /* the picture (VSync) it is stopped at: its next start goes on from there */
