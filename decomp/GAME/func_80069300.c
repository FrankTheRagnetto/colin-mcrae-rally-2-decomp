/* gfx_create_race_scene - Builds the empty 3D scene for a race: resets the drawing settings, makes the top of the scene, room for the moving parts of each car, the sun and the effect pictures. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
extern Vec D_8005AF48;
extern s32 D_800D6B98;
extern s32 D_800D6B9C;
u8 race_get_car_count(void);

static inline void create(void) {
    Vec pos;
    s16 rot[4];

    pos = D_8005AF48;
    sys_fill_memory(rot, 0, 8);
    D_800D6B98 = gfx_create_scene_root();
    D_800D6B9C = gfx_create_camera(&pos, rot, 0, D_800D6B98);
    gfx_mark_node_changed(D_800D6B98);

}

void gfx_create_race_scene(void) {
    gfx_setup_race_scene();
    text_set_unused_value(0);
race_reset_cleanup_mark();
    create();
gfx_stub_scene_setup_numbers(0x25645, 0x4326E, 0xFA0000, 0x10000);
    gfx_alloc_glows((race_get_car_count() * 0x12 + 0x10) & 0xFE);
    gfx_create_sun_light();
    hud_reset_speedo();
    gfx_load_effect_textures();
}
