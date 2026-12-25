/* gfx_update_view_areas - Works out the five possible areas of the screen a view can fill: the whole screen, top half, bottom half, left half and right half. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s32 unk0; s16 w, h; } Scr;
typedef struct { u8 a[0x84]; RECT r; } G;
extern Scr *D_80049A00;
extern RECT D_800D8D74[];
extern G D_800E3A84;

void gfx_update_view_areas(void) {
    D_800E3A84.r.x = 0;
    D_800E3A84.r.y = 0;
    D_800E3A84.r.w = D_80049A00->w;
    D_800E3A84.r.h = D_80049A00->h;
    D_800D8D74[0].x = 0;
    D_800D8D74[0].y = 0;
    D_800D8D74[0].w = D_80049A00->w;
    D_800D8D74[0].h = D_80049A00->h;
    D_800D8D74[1].x = 0;
    D_800D8D74[1].y = 0;
    D_800D8D74[1].w = D_80049A00->w;
    D_800D8D74[1].h = D_80049A00->h / 2;
    D_800D8D74[2].x = 0;
    D_800D8D74[2].y = D_80049A00->h / 2;
    D_800D8D74[2].w = D_80049A00->w;
    D_800D8D74[2].h = D_80049A00->h / 2;
    D_800D8D74[3].x = 0;
    D_800D8D74[3].y = 0;
    D_800D8D74[3].w = D_80049A00->w / 2;
    D_800D8D74[3].h = D_80049A00->h;
    D_800D8D74[4].x = D_80049A00->w / 2;
    D_800D8D74[4].y = 0;
    D_800D8D74[4].w = D_80049A00->w / 2;
    D_800D8D74[4].h = D_80049A00->h;
}
