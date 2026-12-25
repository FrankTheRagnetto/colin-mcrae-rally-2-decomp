/* snd_reset_codriver - Clears everything the co-driver remembers: arrows waiting on screen, sentences waiting to be spoken, countdown and wrong-way marks, for both players. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x0, x4; u32 id : 8; u32 a : 1; u32 b : 1; u32 pad : 22; } Rec;
typedef struct { s32 x0, x4; u32 a : 1; u32 b : 1; u32 pad : 30; } Best;
extern u8 D_800DB20C[];
extern u8 D_800DB214[][5];
extern u8 D_800DB224;
extern Rec D_800DB228[][5];
extern Best D_800DB2C0[];
extern s32 D_800DB3C0[];
extern s32 D_800DB3C8[];

void snd_reset_codriver(void) {
    s32 i, j, k;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            D_800DB228[i][j].id = 0;
            D_800DB228[i][j].x4 = 0;
            D_800DB228[i][j].x0 = 0;
            D_800DB228[i][j].a = 0;
            D_800DB228[i][j].b = 0;
        }
        for (k = 0; k < 5; k++) {
            D_800DB214[i][k] = 0;
        }
        D_800DB3C0[i] = -1;
        D_800DB20C[i] = 0;
        D_800DB3C8[i] = 9999;
        D_800DB224 = 0;
    }
    for (j = 0; j < 5; j++) {
        D_800DB2C0[j].a = 0;
        D_800DB2C0[j].b = 0;
        D_800DB2C0[j].x4 = -1;
        D_800DB2C0[j].x0 = -1;
    }
}
