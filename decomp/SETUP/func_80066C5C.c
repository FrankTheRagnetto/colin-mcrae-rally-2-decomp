/* menu_build_setup_scene - Gets the picture of the set-up screens ready: black background, the 3D scene with its camera, the map pictures for this group of stages with their markers, and the lights. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, z, w; } SVec;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b, c; } Col;
extern SVec D_8005B484;
extern Vec D_8005B48C;
extern s32 D_80075D88;
void gfx_setup_service_scene(void);
void gfx_set_background_dimmed(s32, s32, s32, s32);
void gfx_present_frame(void);
void text_set_unused_value(s32);
void gfx_set_colour_strength(s32);
s32 gfx_create_light(s32, s32, s32, s32, Vec *, SVec *, s32);
void gfx_set_scene_ambient_color(void *);
void gfx_set_ambient_level(s32);
void gfx_set_shine_strength(s32);
void menu_reset_service_cleanup_mark(void);
void gfx_create_setup_scene(void);
void menu_load_stage_maps(void);
void menu_init_stage_map(void);
void menu_fill_weather_forecast(void);

void menu_build_setup_scene(void) {
    SVec rot;
    Col col;
    Vec pos;

    gfx_setup_service_scene();
    gfx_set_background_dimmed(1, 0, 0, 0);
    gfx_present_frame();
    gfx_present_frame();
    text_set_unused_value(0);
    menu_reset_service_cleanup_mark();
    gfx_create_setup_scene();
    menu_load_stage_maps();
    menu_init_stage_map();
    menu_fill_weather_forecast();
    rot = D_8005B484;
    pos = D_8005B48C;
    gfx_create_light(0, 0x9999, 0x9999, 0x9999, &pos, &rot, D_80075D88);
    pos.y = pos.y / 2;
    gfx_set_ambient_level(0x3333);
    col.r = 0xFF;
    col.g = 0xFF;
    col.b = 0xFF;
    col.c = 0xFF;
    gfx_set_scene_ambient_color(&col);
    gfx_set_shine_strength(0);
    gfx_set_colour_strength(0xFF);
}
