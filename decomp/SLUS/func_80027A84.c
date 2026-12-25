/* snd_update_voices - Once per turn of the main loop, starts and stops the sounds that were asked for and frees the voices that have finished. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 p0[7]; u8 state, f8, f9; u8 pA[2]; s32 fC; } Voice;
extern Voice D_80054D44[];
extern s32 D_80054EC4[];
void SpuSetKey(s32, s32);
s32 SpuGetKeyStatus(s32);

void snd_update_voices(void) {
    s32 on, off, i, r;

    on = 0;
    off = 0;
    for (i = 0; i < 24; i++) {
        if (D_80054EC4[i] == 1) {
            on |= 1 << i;
        } else if (D_80054EC4[i] == 2) {
            off |= 1 << i;
        }
        D_80054EC4[i] = 0;
    }
    SpuSetKey(0, off);
    SpuSetKey(1, on);
    for (i = 0; i < 24; i++) {
        r = SpuGetKeyStatus(1 << i);
        if (D_80054D44[i].state == 2 && (r == 1 || r == 2)) {
            D_80054D44[i].state = 3;
        } else if (D_80054D44[i].state == 0 || (D_80054D44[i].state == 3 && (r == 0 || r == 3))) {
            D_80054D44[i].state = 1;
            D_80054D44[i].f8 = 0;
            D_80054D44[i].f9 = 0xFF;
            D_80054D44[i].fC = 0;
        }
    }
}
