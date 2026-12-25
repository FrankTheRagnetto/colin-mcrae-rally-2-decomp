/* gfx_set_stage_fog - On stages marked as foggy, and at night in split screen, sets fog that hides the scenery between 15 and 80 units away and switches the sky off. The fog is black at night, a dark sky colour by day. (a best reading, not sure) */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 r, g, b, cd; } RGB;
typedef struct { u8 pad[0x30]; RGB c; } O;
extern u8 D_800E41D4;
extern RGB D_800E425C;
u8 track_get_stage(void);
u8 race_get_view_count(void);
u8 *trk_get_stage_fog_flag(u8);
u16 track_get_start_time_of_day(void);
void gfx_set_fog(s32, s32, RGB *);

void gfx_set_stage_fog(O *arg0) {
    if (*trk_get_stage_fog_flag(track_get_stage()) != 0 && track_get_start_time_of_day() < 0x834) {
        D_800E425C.r = arg0->c.r / 3;
        D_800E425C.g = arg0->c.g / 3;
        D_800E425C.b = arg0->c.b / 3;
        D_800E425C.cd = 0xFF;
        gfx_set_fog(0xF0000, 0x500000, &D_800E425C);
        D_800E41D4 = 1;
    } else if (track_get_start_time_of_day() >= 0x834 && race_get_view_count() >= 2) {
        D_800E425C.r = 0;
        D_800E425C.g = 0;
        D_800E425C.b = 0;
        D_800E425C.cd = 0xFF;
        gfx_set_fog(0xF0000, 0x500000, &D_800E425C);
        D_800E41D4 = 1;
    }
}
