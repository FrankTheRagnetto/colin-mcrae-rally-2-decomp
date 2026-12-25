/* menu_open_screen - Prepares the picture for the menus: clears the screen, creates an empty 3D scene with its viewpoint, sets the background colour and books the clean-up for later. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 r, g, b, a; } C4;
typedef struct { s32 x, y, z; } V;
typedef struct { s16 x, y, z, w; } SV;
extern V D_8005B120;
extern C4 D_8005B12C;
extern s32 D_80090E7C;
extern s32 D_80090E80;
void gfx_setup_menu_scene(void);
void gfx_set_background_dimmed(s32, s32, s32, s32);
void gfx_present_frame(void);
void gfx_clear_glows(void);
void menu_reset_cleanup_mark(void);
void sys_fill_memory(void *, s32, s32);
s32 gfx_create_scene_root(void);
s32 gfx_create_camera(V *, void *, s32, s32);
void gfx_mark_node_changed(s32);
void gfx_stub_scene_setup_numbers(s32, s32, s32, s32);
void sys_register_cleanup(s32 (*)(void), s32);
void gfx_set_scene_ambient_color(C4 *);
void text_set_unused_value(s32);
void menu_stub_after_graphics_start(void);
s32 menu_free_scene(void);

#define RR (&r)
static inline void mk(V *v, void *r) { *v = D_8005B120; sys_fill_memory(r, 0, 8); }
static inline void clr(void *r) { sys_fill_memory(r, 0, 8); }
static inline SV zero(void) { SV r; sys_fill_memory(&r, 0, 8); return r; }
static inline void init(V *v, void *r) { D_80090E80 = gfx_create_scene_root(); D_80090E7C = gfx_create_camera(v, r, 0, D_80090E80); }
s32 menu_open_screen(void) {
    C4 c = D_8005B12C;
    V v;
    SV r;

    gfx_setup_menu_scene();
    gfx_set_background_dimmed(1, 0, 0, 0);
    gfx_present_frame();
    gfx_present_frame();
    gfx_clear_glows();
    menu_reset_cleanup_mark();
    mk(&v, RR);
    D_80090E80 = gfx_create_scene_root();
    D_80090E7C = gfx_create_camera(&v, RR, 0, D_80090E80);
    gfx_mark_node_changed(D_80090E80);
    gfx_stub_scene_setup_numbers(0x25645, 0x4326E, 0xFA0000, 0x10000);
    sys_register_cleanup(menu_free_scene, 0);
    gfx_set_scene_ambient_color(&c);
    gfx_set_background_dimmed(1, 0x78, 0x90, 0xB5);
    text_set_unused_value(0);
    menu_stub_after_graphics_start();
    return 1;
}

