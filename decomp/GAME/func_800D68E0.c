/* gfx_switch_rain - Starts or stops the rain or snow in a view when the wanted weather differs from the current one; when stopping, it waits until the last drops have gone. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a, b; u8 pad[0x4C]; s32 x54, x58, x5C; u8 p2[0x14]; s16 x74; } S;
extern s32 D_800E3D38; s32 math_mul_fixed(s32, s32);
void gfx_switch_rain(S *p, s32 arg1) {
    if (p->b != p->a) {
        if (p->a == 0) {
            if ((u32)(p->b - 1) < 2) {
                p->x58 = 0;
                p->x5C = math_mul_fixed(math_mul_fixed(D_800E3D38, p->x54), p->x74 << 16);
                p->a = p->b;
                gfx_move_precipitation(0, p, arg1);
            }
        } else if ((u32)(p->a - 1) < 2) {
            if (p->b == 0) {
                p->x5C = 0;
                if (p->x58 == 0) p->a = p->b;
            }
        }
    }
}
