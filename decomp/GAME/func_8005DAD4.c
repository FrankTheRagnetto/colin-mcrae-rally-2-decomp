/* gfx_load_sun_test_spot - Loads a small picture whose place in video memory is then used to hold the pixels copied from the sun's position. (a best reading, not sure) */
typedef unsigned short u16; typedef int s32;
typedef struct { u16 x, y; } XY;
typedef struct { u16 pad[6]; XY pos; } Obj;
extern XY D_800D6AD8;
extern Obj *D_800D6AE0;
s32 cd_take_next_pack_item(void);
Obj *gfx_load_picture(s32, s32);

void gfx_load_sun_test_spot(void) {
    s32 temp_v0;
    Obj *p;

    temp_v0 = cd_take_next_pack_item();
    if (temp_v0 != 0) {
        p = gfx_load_picture(temp_v0, 0);
        D_800D6AE0 = p;
        D_800D6AD8.x = p->pos.x;
        D_800D6AD8.y = p->pos.y;
        return;
    }
    D_800D6AE0 = 0;
}
