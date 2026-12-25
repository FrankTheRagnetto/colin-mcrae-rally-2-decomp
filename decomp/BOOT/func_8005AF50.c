/* gfx_show_legal_screen - Shows the legal notice picture at power-on, centred across the screen on a dimmed blue-grey background, then switches the background off again. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad[0x1C]; Rect r; } Spr;
typedef struct { s32 p0; s16 w, h; } Scr;
typedef struct { u8 c[4]; } Col;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005ADA8[];
extern Col D_8005ADB8;
extern Spr *D_8005CE74;
extern u8 D_8007C2F8[];
u8 *loading_get_main_folder(void);
void gfx_present_frame(void);
void gfx_set_background_dimmed(s32, s32, s32, s32);
void sprintf(u8 *, u8 *, u8 *);
void func_80028448(s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, Col *, s32, s32);
Spr *gfx_load_picture(u8 *, s32);

void gfx_show_legal_screen(void) {
    Rect r;

    if (D_8005CE74 == 0) {
        sprintf(D_80054B6C, D_8005ADA8, loading_get_main_folder());
        D_8005CE74 = gfx_load_picture(D_8007C2F8, 0);
        func_80028448(0);
    }
    if (D_8005CE74 != 0) {
        Col col = D_8005ADB8;
        r.w = D_8005CE74->r.w;
        r.h = D_8005CE74->r.h;
        r.x = D_80049A00->w / 2 - r.w / 2;
        r.y = D_80049A00->h * 200 / 480;
        gfx_set_background_dimmed(1, 0x78, 0x90, 0xB5);
        gfx_draw_picture_part(D_8005CE74, &D_8005CE74->r, &r, &col, 0, 0);
        gfx_present_frame();
        gfx_draw_picture_part(D_8005CE74, &D_8005CE74->r, &r, &col, 0, 0);
        gfx_present_frame();
        gfx_set_background_dimmed(0, 0, 0, 0);
        gfx_present_frame();
    }
}
