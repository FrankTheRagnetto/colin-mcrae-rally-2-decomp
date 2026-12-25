/* race_advance_car_progress - Moves a car's progress along the route one point at a time up to where it is now, so that no checkpoint, lap or finish is missed, also when it drives backwards. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s16 pos; u8 pad2[0xE]; u16 unk10; s16 unk12; u8 pad14[2]; u8 unk16; u8 pad17[5]; } Ent;
typedef struct { u8 pad0[8]; s32 n; u8 padC[0x39]; u8 unk45, unk46; } Glob;
extern Ent D_800E2480[];
extern Glob D_800E2530;
void race_check_checkpoint(s32, s32);
void trk_apply_draw_distance_mark(u8, s32, s32);
void race_check_car_finished(s32);
void race_count_lap_crossing(s32, s32, s32);
void race_pass_checkpoint_open_lap(s32, s32);

void race_advance_car_progress(s32 arg0, s32 arg1) {
    s32 pos, old, dir, n, diff, end;

    if (arg1 != D_800E2480[arg0].pos) {
        diff = arg1 - D_800E2480[arg0].pos;
        if (D_800E2530.unk46 == 0) {
            dir = -1;
            if (diff > 0) {
                dir = 1;
            }
        } else {
            if (diff < -50 || (diff > 0 && diff < 50)) {
                dir = 1;
            } else {
                dir = -1;
            }
        }
        pos = D_800E2480[arg0].pos;
        end = arg1;
        for (n = 0; pos != end && n < D_800E2530.n; n++) {
            old = pos;
            pos += dir;
            D_800E2480[arg0].unk12 += dir;
            if (D_800E2480[arg0].unk10 < D_800E2480[arg0].unk12) {
                D_800E2480[arg0].unk10 = D_800E2480[arg0].unk12;
            }
            if (pos < 0) {
                pos = D_800E2530.n - 1;
            }
            if (pos >= D_800E2530.n) {
                pos = 0;
            }
            if (D_800E2530.unk46) {
                race_count_lap_crossing(arg0, old, pos);
            }
            if (D_800E2530.unk45) {
                race_pass_checkpoint_open_lap(arg0, pos);
            } else {
                race_check_checkpoint(arg0, pos);
            }
            race_check_car_finished(arg0);
            trk_apply_draw_distance_mark(arg0, pos, dir);
        }
        D_800E2480[arg0].pos = end;
        D_800E2480[arg0].unk16 = 1;
    }
}
