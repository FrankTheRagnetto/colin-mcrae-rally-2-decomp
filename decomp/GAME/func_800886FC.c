/* car_find_touching_corners - Checks which of the eight corners of the car's box touch the ground, lists them, and notes when the whole car is in the air. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 v; s32 a, b; } Tri;
typedef struct { u8 p0[0x248]; Tri t[8]; u8 p1[0x890 - 0x2A8]; s32 lim[8]; u8 p2[0xACC - 0x8B0]; s8 st[8]; s8 cnt; s8 all; s8 list[8]; } W;
extern W *D_800DB1CC;

void car_find_touching_corners(void) {
    s32 i;

    D_800DB1CC->cnt = 0;
    D_800DB1CC->all = 1;
    for (i = 7; i >= 0; i--) {
        if (D_800DB1CC->t[i].v <= D_800DB1CC->lim[i] + 0x1999) {
            D_800DB1CC->all = D_800DB1CC->st[i] = 0;
            D_800DB1CC->list[D_800DB1CC->cnt++] = i;
        } else {
            D_800DB1CC->st[i] = 1;
        }
    }
}
