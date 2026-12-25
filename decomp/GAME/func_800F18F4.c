/* gfx_update_firework_flash - Lights up the whole scene for a moment in the colour of a firework that has just burst, then lets the light go back to normal. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 r, g, b, a; } Col;
extern Col D_800DB7C8;
extern s32 D_800DB7D0;
extern Col D_800DB804;
void gfx_set_scene_ambient_color(void *);
s32 func_8003E284(s32);
s32 math_mul_fixed(s32, s32);

void gfx_update_firework_flash(void) {
    Col col;
    s32 k, v;

k = func_8003E284(D_800DB7D0) << 2;
    v = math_mul_fixed(D_800DB7C8.r << 16, k) >> 16;
    v += D_800DB804.r;
    if (v >= 0x100) {
        v = 0xFF;
    }
    col.r = v;
    v = math_mul_fixed(D_800DB7C8.g << 16, k) >> 16;
    v += D_800DB804.g;
    if (v >= 0x100) {
        v = 0xFF;
    }
    col.g = v;
    v = math_mul_fixed(D_800DB7C8.b << 16, k) >> 16;
    v += D_800DB804.b;
    if (v >= 0x100) {
        v = 0xFF;
    }
    col.b = v;
    D_800DB7D0 -= 0x8000;
    if (D_800DB7D0 < 0) {
        D_800DB7D0 = 0;
    }
    gfx_set_scene_ambient_color(&col);
}
