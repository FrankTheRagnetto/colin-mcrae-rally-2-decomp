/* car_reset_cheat_shots - Gets the shots of the bonus shooting cheat ready at the start of a race: clears all 18 (three per car) and prepares a hidden glow for each. (a best reading, not sure) */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
extern Vec D_800DEA9C;
extern Vec D_800DEAAC;
extern u8 D_800EFA70[];
extern s32 D_800EFA84[];
extern void *D_800EFC94[];
extern s32 D_800EFCDC[];
extern Vec D_800EFD24[];
extern s16 D_800EFDFC[];
void sys_fill_memory(void *, s32, s32);
void *gfx_create_glow(s32, Vec *, Vec *, Vec *, s32, s32, s32, s32, s32, s32, s32, Vec *, s32);
void gfx_switch_glow(void *, s8);

void car_reset_cheat_shots(void) {
    Vec v;
    s32 i, j;

    sys_fill_memory(&v, 0, sizeof(Vec));
    for (i = 0; i < 18; i++) {
        D_800EFA70[i] = 0;
        D_800EFC94[i] = gfx_create_glow(1, &v, &v, &v, 0x3333, 0x3333, D_800DEA9C.z, D_800DEAAC.z, 0x10000, 0, 0xB4, &v, 0x20000);
        gfx_switch_glow(D_800EFC94[i], 0);
        D_800EFCDC[i] = 0;
        D_800EFDFC[i] = -1;
        D_800EFD24[i].x = 0;
        D_800EFD24[i].y = 0x10000;
        D_800EFD24[i].z = 0;
    }
    for (j = 5; j >= 0; j--) {
        D_800EFA84[j] = 0;
    }
}
