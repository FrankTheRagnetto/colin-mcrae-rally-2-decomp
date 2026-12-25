/* trk_load_ground_map - Sets up the stage's ground map after loading: the search grid, the triangle lists and the surface type of every triangle. */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef signed char s8; typedef int s32; typedef unsigned int u32;
extern u16 D_800D7048;
extern u8 *D_800DE3E8;
extern u16 *D_800DE3EC;
extern s32 *D_800DE3FC[];
extern u16 *D_800DE410;
extern u16 *D_800DE414;
extern u8 *D_800DE418;
extern s16 D_800DE41C[];
extern u16 *D_800DE428;
extern s8 *D_800DE42C;
s32 trk_free_ground_map(void);
void sys_register_cleanup(s32 (*)(void), s32);

void trk_load_ground_map(u8 *arg0) {
    u8 *p;
    s32 i;

    D_800DE3E8 = arg0;
    p = arg0;
    D_800DE418 = p;
    p += 8;
    for (i = 0; i < 5; i++) {
        D_800DE41C[i] = *(u16 *)p;
        p += 2;
    }
    p += 2;
    for (i = 0; i < 5; i++) {
        D_800DE3FC[i] = (s32 *)p;
        p += D_800DE41C[i] * 4;
    }
    D_800D7048 = *(u16 *)p;
    p += 2;
    D_800DE42C = (s8 *)p;
    p += D_800D7048;
    i = D_800D7048 & 3;
    if (i) {
        u8 *q = p + 4;
        p = q - i;
    }
    D_800DE428 = (u16 *)p;
    p += 2;
    D_800DE3EC = (u16 *)p;
    p += *D_800DE428 * 2;
    D_800DE410 = (u16 *)p;
    D_800DE414 = (u16 *)(p + 2);
    sys_register_cleanup(trk_free_ground_map, 0);
}
