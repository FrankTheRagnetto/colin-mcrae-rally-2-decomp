/* menu_draw_frame - Draws one frame of the menus: puts the viewpoint in place, draws the current menu, then the 3D scene, and shows the picture unless showing is switched off. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { s32 a, b; } R;
typedef struct { s32 p; s16 w, h; } Scr;
typedef struct { s32 f0, f4, w, h; s32 q[34]; } Cfg;
extern Scr *D_80049A00;
extern u8 D_80056BB0[];
extern const V D_8005B120;
extern s32 D_80090E7C;
extern s32 D_80090E80;
extern u8 D_80090E84;
void sys_fill_memory(void *, s32, s32);
void gfx_stub_scene_setup_numbers(s32, s32, s32, s32);
void gfx_stub_before_view_draw(s32, s32, void *, s32);
void gfx_present_frame(void);
void gfx_draw_scene(s32, s32, void *, s32);
void gfx_set_node_rotation(s32, R *);
void gfx_set_node_position(s32, V *);
void menu_draw_current_page(void);

typedef union { Cfg cfg; struct { V v; s32 pad; R r; } cam; } U;

void menu_draw_frame(void) {
    Cfg cfg;
    U u;
    u8 *m;

    sys_fill_memory(&u.cfg, 0, sizeof(Cfg));
    u.cfg.w = D_80049A00->w;
    u.cfg.h = D_80049A00->h;
    cfg = u.cfg;
    u.cam.v = D_8005B120;
    sys_fill_memory(&u.cam.r, 0, sizeof(R));
    m = D_80056BB0;
    gfx_set_node_position(D_80090E7C, &u.cam.v);
    gfx_set_node_rotation(D_80090E7C, &u.cam.r);
    gfx_stub_scene_setup_numbers(0x25645, 0x4326E, 0xFA0000, 0x10000);
    menu_draw_current_page();
    gfx_stub_before_view_draw(D_80090E80, D_80090E7C, m, 0);
    gfx_draw_scene(D_80090E80, D_80090E7C, m, 0);
    if (D_80090E84 == 0) {
        gfx_present_frame();
    }
}
