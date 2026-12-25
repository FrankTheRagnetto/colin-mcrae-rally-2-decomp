/* gfx_load_stage_light - Picks the light settings that match the stage's start and end time of day out of the 48 in the stage file, applies them, and switches the night flag on from nine in the evening. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 pad[0x48]; u8 unk48[6]; } O;
extern O *D_800E2D10;
extern O *D_800E2D14;
u16 track_get_start_time_of_day(void);
u16 trk_get_end_time_of_day(void);
void trk_set_night(s32);
void gfx_set_colour_strength(s32);
void cd_rewind_pack(void);
s32 cd_take_next_pack_item(void);
void gfx_apply_stage_light(O *, O *);
void gfx_adjust_stage_lights(O *, O *);
void gfx_pick_stage_lights(u16, u16, s32 *, O **, O **);
void gfx_create_night_headlight(void);

void gfx_load_stage_light(void) {
    s32 a[0x30];
    u8 b[6];
    s32 i, v;

    for (i = 0; i < 0x16; i++) {
        cd_take_next_pack_item();
    }
    for (i = 0; i < 0x30; i++) {
        a[i] = cd_take_next_pack_item();
    }
    cd_rewind_pack();
    gfx_pick_stage_lights(track_get_start_time_of_day(), trk_get_end_time_of_day(), a, &D_800E2D10, &D_800E2D14);
    gfx_adjust_stage_lights(D_800E2D10, D_800E2D14);
    if (D_800E2D10 != 0 && D_800E2D14 != 0) {
        for (i = 0; i < 6; i++) {
            v = (D_800E2D10->unk48[i] + D_800E2D14->unk48[i]) >> 1;
            if (v >= 0x100) {
                v = 0xFF;
            }
            b[i] = v;
        }
        gfx_apply_stage_light(D_800E2D10, D_800E2D14);
        gfx_set_colour_strength(b[0]);
        if (track_get_start_time_of_day() >= 0x834) {
            trk_set_night(1);
            gfx_create_night_headlight();
        } else {
            trk_set_night(0);
        }
    }
}
