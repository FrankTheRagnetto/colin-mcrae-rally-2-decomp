/* sys_init_engine_at_boot - First job at power-on: prepares the drawing system, puts up the legal notice, and creates an empty 3D scene with one viewpoint in it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z, w; } SV;
extern V3 D_8005ADBC;
extern SV D_8005ADC8;
extern s32 D_8005CE6C;
extern s32 D_8005CE70;

void sys_init_engine_at_boot(void) {
    V3 pos;
    SV rot;

    gfx_setup_menu_scene();
    gfx_set_background_dimmed(0, 0, 0, 0);
    gfx_show_legal_screen();
    loading_index_tracks_folder();
    text_set_unused_value(0);
    sys_reset_boot_cleanup_level();
    pos = D_8005ADBC;
    rot = D_8005ADC8;
    D_8005CE70 = gfx_create_scene_root();
    D_8005CE6C = gfx_create_camera(&pos, &rot, 0, D_8005CE70);
    gfx_mark_node_changed(D_8005CE70);
    gfx_stub_scene_setup_numbers(0x25645, 0x4326E, 0xFA0000, 0x10000);
}
