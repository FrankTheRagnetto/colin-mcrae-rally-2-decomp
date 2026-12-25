/* menu_draw_part_pointers - Draws the lines that link the chosen menu entry to the places on the car it is about: four lines come down from the car, meet in one and reach the menu. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w, h; u8 pad8[0x30]; u8 unk38[1]; } Scr;
typedef struct { u8 p0[0x1C]; Rect r; } Tex;
typedef struct { s16 unk0, x, unk4, y; } Item;
extern Scr *D_80049A00;
extern u8 D_80075D28[];
extern Tex *D_80077BC8;
extern Rect D_80078CD0;
extern Rect D_80078D58;
extern Item D_80078D60[][4];
void gfx_draw_filled_box(void *, Rect *, void *, s32);
u8 gfx_draw_color_box(void *, Rect *, void *, s32);
void gfx_draw_picture_part(Tex *, Rect *, Rect *, void *, s32, s32);

void menu_draw_part_pointers(s32 arg0) {
    Rect t;
    s32 i, min, max, mid;

    D_80078D58.w = 2;
    D_80078CD0.h = 2;
    if (D_80077BC8 != 0) {
        t.w = D_80077BC8->r.w;
        t.h = D_80077BC8->r.h;
    }
    for (i = 0; i < 4; i++) {
        s32 x, y;

        D_80078D58.x = x = D_80078D60[arg0][i].x;
        y = D_80078D60[arg0][i].y;
        D_80078D58.y = y;
        y += 10;
        D_80078D58.h = D_80049A00->h * 245 / 480 - y;
        if (!(i & 1)) {
            gfx_draw_filled_box(D_80049A00->unk38, &D_80078D58, D_80075D28, 1);
        } else {
            gfx_draw_color_box(D_80049A00->unk38, &D_80078D58, D_80075D28, 0);
        }
        if (i == 0) {
            min = max = D_80078D58.x;
        } else if (D_80078D58.x < min) {
            min = D_80078D58.x;
        } else if (D_80078D58.x > max) {
            max = D_80078D58.x;
        }
        if (D_80077BC8 != 0) {
            t.x = D_80078D58.x - 3;
            t.y = D_80078D58.y - 3;
            if (!(i & 1)) {
                gfx_draw_picture_part(D_80077BC8, &D_80077BC8->r, &t, D_80075D28, 0, 1);
            } else {
                gfx_draw_picture_part(D_80077BC8, &D_80077BC8->r, &t, D_80075D28, 0, 0);
            }
        }
    }
    if (max != min) {
        D_80078CD0.x = min;
        D_80078CD0.y = D_80049A00->h * 245 / 480 - 10;
        D_80078CD0.w = max - min + 2;
        gfx_draw_color_box(D_80049A00->unk38, &D_80078CD0, D_80075D28, 0);
    }
    mid = (max - min) / 2 + min;
    D_80078D58.x = mid;
    D_80078D58.y = D_80049A00->h * 245 / 480 - 10;
    if (D_80049A00->w * 228 / 640 >= mid) {
        D_80078D58.h = D_80049A00->h * 255 / 480 - D_80049A00->h * 245 / 480;
        gfx_draw_color_box(D_80049A00->unk38, &D_80078D58, D_80075D28, 0);
    } else {
        D_80078D58.h = D_80049A00->h * 276 / 480 - D_80049A00->h * 245 / 480;
        gfx_draw_color_box(D_80049A00->unk38, &D_80078D58, D_80075D28, 0);
        D_80078CD0.x = D_80049A00->w * 229 / 640;
        D_80078CD0.y = D_80049A00->h * 276 / 480 - 10;
        D_80078CD0.w = mid - D_80078CD0.x + 2;
        gfx_draw_color_box(D_80049A00->unk38, &D_80078CD0, D_80075D28, 0);
    }
}
