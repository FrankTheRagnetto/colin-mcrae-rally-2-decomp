/* menu_draw_picture_frame - Draws a frame of a menu-side screen that has no menu on it: at most one picture at the lower left, then the 3D scene, and shows it unless showing is switched off. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s32 a, b, w, h; s32 rest[34]; } Big;
typedef struct { s32 x, y, z; } V;
typedef union { Big view; struct { Col col; s32 pad; Rect src, dst; V mid; } d; } U;
typedef struct { u8 pad0[4]; s16 w, h; } Scr;
typedef struct { u8 pad0[0x1C]; Rect r; } Spr;
extern Scr *D_80049A00;
extern u8 D_80056BB0[];
extern const Col D_8005B12C;
extern s32 D_80090E7C;
extern s32 D_80090E80;
extern u8 D_80090E84;
extern Spr *D_80090E88;
void sys_fill_memory(void *, s32, s32);
void gfx_stub_scene_setup_numbers(s32, s32, s32, s32);
void gfx_stub_before_view_draw(s32, s32, u8 *, s32);
void gfx_present_frame(void);
void gfx_draw_scene(s32, s32, u8 *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, Col *, s32, s32);

void menu_draw_picture_frame(void) {
    Big view;
    U u;
    u8 *p;

    sys_fill_memory(&u.view, 0, sizeof(Big));
    u.view.w = D_80049A00->w;
    u.view.h = D_80049A00->h;
    view = u.view;
    u.d.col = D_8005B12C;
    sys_fill_memory(&u.d.mid, 0, sizeof(V));
    p = D_80056BB0;
    gfx_stub_scene_setup_numbers(0x25645, 0x4326E, 0xFA0000, 0x10000);
    if (D_80090E88 != 0) {
        u.d.src.x = D_80090E88->r.x;
        u.d.src.y = D_80090E88->r.y;
        u.d.src.w = D_80090E88->r.w;
        u.d.src.h = D_80090E88->r.h;
        u.d.dst.x = D_80049A00->w * 12 / 640;
        u.d.dst.y = D_80049A00->h * 186 / 480;
        u.d.dst.w = u.d.src.w;
        u.d.dst.h = u.d.src.h;
        u.d.mid.x = u.d.src.w / 2;
        u.d.mid.y = u.d.src.h / 2;
        gfx_draw_picture_part(D_80090E88, &u.d.src, &u.d.dst, &u.d.col, 0, 0);
    }
    gfx_stub_before_view_draw(D_80090E80, D_80090E7C, p, 0);
    gfx_draw_scene(D_80090E80, D_80090E7C, p, 0);
    if (!D_80090E84) {
        gfx_present_frame();
    }
}
