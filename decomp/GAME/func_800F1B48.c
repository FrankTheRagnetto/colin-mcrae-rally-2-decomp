/* gfx_set_firework_base_light - Sets the normal scene light for the fireworks scene, a little darker than usual, and clears any flash. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 r, g, b, pad; } Col;
extern Col D_800DB7C8;
extern s32 D_800DB7D0;
extern Col D_800DB804;

void gfx_set_firework_base_light(Col *arg0) {
    D_800DB804.r = arg0->r * 5 / 6;
    D_800DB804.g = arg0->g * 5 / 6;
    D_800DB804.b = arg0->b * 5 / 6;
    D_800DB7C8.r = 0xFF;
    D_800DB7C8.g = 0xFF;
    D_800DB7C8.b = 0xFF;
    D_800DB7D0 = 0;
}
