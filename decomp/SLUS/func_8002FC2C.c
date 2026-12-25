/* gfx_clear_glows - Removes all the glowing lamps, leaving their places free. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x0; u8 p4[0x54]; } S;
extern s32 D_80049DD8;
extern s32 D_80049DDC;
extern S *D_80057E78;

void gfx_clear_glows(void) {
    s32 i;
    for (i = 0; i < D_80049DDC; i++) {
        D_80057E78[i].x0 = 0;
    }
    D_80049DD8 = 0;
}
