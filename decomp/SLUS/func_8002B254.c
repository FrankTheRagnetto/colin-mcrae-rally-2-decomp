/* gfx_set_view_scale - Prepares the stretch that fits the 3D picture to the screen, flipping it left-right or upside down if asked, and gives it to all five screen layouts (full, halves). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[3][4]; } M;
typedef struct { M m; u8 p[0x5C]; s32 a, b; s32 c; } O;
extern u16 *D_80049A00;
extern u8 D_80049C8D;
extern u8 D_80049C8E;
extern u8 D_80049C8F;
extern V D_80049C90[];
extern M D_80049CF8;
extern O D_80056BB0[];
void math_make_scale_transform(M *, V *);
void gfx_set_view_scale(void) {
    V v;
    s32 i;
    v = D_80049C90[*D_80049A00];
    if (D_80049C8D) v.x = -v.x;
    if (D_80049C8E) v.y = -v.y;
    if (D_80049C8F) v.x = v.x * 3 / 4;
    math_make_scale_transform(&D_80049CF8, &v);
    for (i = 0; i < 5; i++) {
        D_80056BB0[i].m = D_80049CF8;
        D_80056BB0[i].a = D_80049CF8.m[0][0];
        D_80056BB0[i].b = D_80049CF8.m[1][0];
    }
}
