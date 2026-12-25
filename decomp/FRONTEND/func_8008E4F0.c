/* menu_draw_arcade_trails - On the main menu, when the arcade entry is highlighted, draws six runners, each with a tail of small pictures, moving along the curved line behind the menu. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad[0x1C]; Rect r; } Spr;
typedef struct { s32 p0; s16 w, h; } Scr;
typedef struct { u8 c[4]; } Col;
typedef struct { s32 x, y; } P;
extern Scr *D_80049A00;
extern Col D_8005B5D0;
extern Col D_8005B5D4;
extern Rect D_800A3D84;
extern s32 D_800A3DDC[6][10];
extern s32 D_800A3F84;
extern P D_800A48EC[];
extern Spr *D_800A491C[];
void gfx_draw_picture_part(Spr *, Rect *, Rect *, Col *, s32, s32);
void menu_get_curve_point(s32, s32, P *);

void menu_draw_arcade_trails(void) {
    Col a = D_8005B5D0;
    Col b = D_8005B5D4;
    s32 i, j;

    for (i = 0; i < 6; i++) {
        for (j = 9; j >= 0; j--) {
            
            menu_get_curve_point(D_800A3F84, D_800A3DDC[i][j], &D_800A48EC[i]);
            D_800A3D84.x = D_800A48EC[i].x * D_80049A00->w / 640 - 2;
            D_800A3D84.y = D_800A48EC[i].y * D_80049A00->h / 480 + 3;
            D_800A3D84.w = D_800A491C[j * 4 / 10]->r.w;
            D_800A3D84.h = D_800A491C[j * 4 / 10]->r.h;
            if (j == 0) {
                gfx_draw_picture_part(D_800A491C[0], &D_800A491C[0]->r, &D_800A3D84, &a, 0, 0);
            } else {
                gfx_draw_picture_part(D_800A491C[j * 4 / 10], &D_800A491C[j * 4 / 10]->r, &D_800A3D84, &b, 0, 0);
            }
        }
    }
}
