/* gfx_update_particle_tint - Works out from the scene's general light how much to darken small coloured bits, such as flying debris, so they do not glow at night. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x; s32 y; s32 z; } Vec;
extern Vec D_800D7290;
void gfx_get_scene_ambient_color(u8 *);
s32 math_mul_fixed(s32, s32);

void gfx_update_particle_tint(void) {
    u8 col[3];

    gfx_get_scene_ambient_color(col);
    D_800D7290.x = math_mul_fixed(col[0] << 0x10, 0xA3D) + 0x3333;
    if (D_800D7290.x > 0x10000) {
        D_800D7290.x = 0x10000;
    }
    D_800D7290.y = math_mul_fixed(col[1] << 0x10, 0xA3D) + 0x3333;
    if (D_800D7290.y > 0x10000) {
        D_800D7290.y = 0x10000;
    }
    D_800D7290.z = math_mul_fixed(col[2] << 0x10, 0xA3D) + 0x3333;
    if (D_800D7290.z > 0x10000) {
        D_800D7290.z = 0x10000;
    }
}
