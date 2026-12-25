/* gfx_create_setup_scene - Creates the empty 3D scene of the set-up screens, puts a camera in it and sets the general light colour. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, z, w; } SVec;
typedef struct { s32 x, y, z, w; } Vec;
typedef struct { s32 x, y, z; } Vec3;
typedef struct { u8 r, g, b, c; } Col;
extern u8 D_80054B6C[];
extern u8 D_80056BB0[];
extern Vec3 D_8005B448;
extern Vec3 D_8005B454;
extern Col D_8005B460;
extern u8 D_8005B464[];
extern s32 D_80075D84;
extern s32 D_80075D88;
void sys_fill_memory(void *, s32, s32);
void gfx_stub_scene_setup_numbers(s32, s32, s32, s32);
void gfx_stub_before_view_draw(s32, s32, void *, s32);
void puts(u8 *);
s32 gfx_create_scene_root(void);
void gfx_mark_node_changed(s32);
s32 gfx_create_camera(Vec3 *, SVec *, s32, s32);
void sprintf();
void gfx_set_scene_ambient_color(void *);

void gfx_create_setup_scene(void) {
    Vec3 pos;
    Vec3 dir;
    SVec rot;
    Col col;
    u8 *p;

    pos = D_8005B448;
    dir = D_8005B454;
    p = D_80056BB0;
    sys_fill_memory(&rot, 0, 8);
    col = D_8005B460;
    D_80075D88 = gfx_create_scene_root();
    sprintf(D_80054B6C, D_8005B464, D_80075D88);
    puts(D_80054B6C);
    D_80075D84 = gfx_create_camera(&pos, &rot, 0, D_80075D88);
    gfx_mark_node_changed(D_80075D88);
    gfx_set_scene_ambient_color(&col);
    gfx_stub_scene_setup_numbers(0x2AAC0, 0x4326E, 0xFA0000, 0x10000);
    gfx_stub_before_view_draw(D_80075D88, D_80075D84, p, 0);
}
