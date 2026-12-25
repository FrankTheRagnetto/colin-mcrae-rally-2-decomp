/* gfx_set_draw_distance - Sets how far away things are still drawn, never beyond the distance chosen when the view was set up. */
typedef int s32;
extern s32 D_80049D48;
extern s32 D_80056778;
s32 math_mul_fixed(s32, s32);

void gfx_set_draw_distance(s32 arg0) {
    s32 n = math_mul_fixed(arg0, 0x1C000);

    D_80049D48 = n / 2048;
    if (D_80049D48 > D_80056778) {
        D_80049D48 = D_80056778;
    }
}
