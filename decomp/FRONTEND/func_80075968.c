/* menu_draw_display_options - Draws the display options page: screen position, how the split screen is divided, ghost car on or off, and miles or kilometres, with the current choice of each lit. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { u8 p[0x1C]; Rect r; } Tex;
typedef struct { s32 f0; s16 id; u8 p[2]; s16 v; u8 n, sel; s32 fC, f10; } I;
typedef struct { u8 *str; s16 id; s8 count, sel; s32 alt, uC; I it[1]; } M;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern Col D_80091974;
extern Col D_80091978;
extern Col D_80091980;
extern Col D_80091984;
#define PICK_ 1
#define PICK col = arg0->it[i].sel == j ? &D_80091974 : &D_80091978;
#define PICK2 cc = arg0->it[i].sel == j ? &D_80091974 : &D_80091978;
extern Rect D_8009AA90;
void menu_draw_main_strip(M *, s32, s32);
extern Tex *D_8009ADF8;
extern Tex *D_8009ADFC;
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void gfx_draw_picture_part(Tex *, Rect *, Rect *, Col *, s32, s32);
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void menu_draw_path_step(s32, s32, Col *, s32, u8 *);
void menu_draw_elapsed_time(void);
M *menu_get_main_page(void);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);

void menu_draw_display_options(M *arg0) {
    s32 w0 = D_80049A00->w * 100 / 640;
    Rect dst = { w0, 0, D_8009ADFC->r.w, D_8009ADFC->r.h };
    s32 off;
    s32 j;
    s32 x, hx, hy, i, y0;
    Col *hc;
    Col *c;
    Col *col;

    off = 0;
    menu_draw_elapsed_time();
    hx = D_80049A00->w * 24 / 640;
    hy = D_80049A00->h * 46 / 480 + 6;
    if (arg0->alt != 0 && arg0 != menu_get_main_page()) {
        hx = menu_draw_heading_trail(arg0->alt, hx, hy, 0, 1, 0, -1);
    }
    hc = &D_80091974;
    if (arg0->str) {
        strcpy(D_80054B6C, arg0->str);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(hx, hy, hc, 1, D_80054B6C);
    { s32 t = D_80049A00->h * 46 / 480; s32 u = D_80049A00->h * 8 / 480; y0 = (u + t + D_80049A00->h * 384 / 480) / 2; }
    y0 -= (arg0->count + off) * (D_80049A00->h * 36 / 480) / 2;
    { c = arg0->sel == 0 ? &D_80091980 : &D_80091984;
    D_8009AA90.x = D_80049A00->w * 99 / 640;
    D_8009AA90.y = y0;
    D_8009AA90.w = D_80049A00->w * 282 / 640;
    D_8009AA90.h = 2;
    gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, c, 0); } 
    for (i = 0; i < arg0->count + off; i++) {
        
        dst.y = y0 + i * (D_80049A00->h * 36 / 480) + D_80049A00->h / 24 - D_8009ADFC->r.h / 2;
        if (arg0->sel == i + off) {
            col = &D_80091974;
            gfx_draw_picture_part(D_8009ADFC, &D_8009ADFC->r, &dst, &D_80091974, 0, 0);
        } else {
            col = &D_80091978;
            gfx_draw_picture_part(D_8009ADF8, &D_8009ADF8->r, &dst, &D_80091978, 0, 0);
        }
        switch (arg0->it[i].v) {
        case 3:
            strcpy(D_80054B6C, text_get_string(arg0->it[i].id));
            x = D_80049A00->w * 122 / 640;
            text_draw_string(1, D_80054B6C, x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            for (j = 0; j < arg0->it[i].n; j++) {
                PICK
                x += D_80049A00->w * 10 / 640 + text_measure_width(1, D_80054B6C);
                text_draw_string(1, text_get_string(j + 0x11E), x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
                strcpy(D_80054B6C, text_get_string(j + 0x11E));
            }
            break;
        case 4:
            
            strcpy(D_80054B6C, text_get_string(arg0->it[i].id));
            x = D_80049A00->w * 122 / 640;
            text_draw_string(1, D_80054B6C, x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            for (j = 0; j < arg0->it[i].n; j++) {
                PICK
                x += D_80049A00->w * 10 / 640 + text_measure_width(1, D_80054B6C);
                text_draw_string(1, text_get_string(j + 0x13B), x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
                strcpy(D_80054B6C, text_get_string(j + 0x13B));
            }
            break;
        case 2:
            strcpy(D_80054B6C, text_get_string(arg0->it[i].id));
            x = D_80049A00->w * 122 / 640;
            text_draw_string(1, D_80054B6C, x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            for (j = 0; j < arg0->it[i].n; j++) {
                PICK
                x += D_80049A00->w * 10 / 640 + text_measure_width(1, D_80054B6C);
                text_draw_string(1, text_get_string(0x11D - j), x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
                strcpy(D_80054B6C, text_get_string(0x11D - j));
            }
            break;
        case 0:
            strcpy(D_80054B6C, text_get_string(arg0->it[i].id));
            x = D_80049A00->w * 122 / 640;
            text_draw_string(1, D_80054B6C, x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            for (j = 0; j < arg0->it[i].n; j++) {
                PICK
                x += D_80049A00->w * 10 / 640 + text_measure_width(1, D_80054B6C);
                text_draw_string(1, text_get_string(j + 0x120), x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
                strcpy(D_80054B6C, text_get_string(j + 0x120));
            }
            break;
        default:
            hc = &D_80091974; hc = &D_80091978;
            text_draw_string(1, text_get_string(arg0->it[i].id), D_80049A00->w * 122 / 640, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            break;
        }
        
        {
             c = (arg0->sel == i + off || arg0->sel == i + 1) ? &D_80091980 : &D_80091984;
            D_8009AA90.y = y0 + (i + 1) * (D_80049A00->h * 36 / 480);
            gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, c, 0);
        }
    }
    menu_draw_main_strip(menu_get_main_page(), 0, 0);
}
