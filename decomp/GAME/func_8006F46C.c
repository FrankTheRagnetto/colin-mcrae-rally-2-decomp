/* race_note_checkpoint_pass - When a car passes a timing point, stores its time there and in which place it came through, and tells the car ahead who is right behind it. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s32 unk0; s32 t[31]; s8 unk80, unk81, unk82, unk83, unk84, unk85, unk86, unk87; } Car;
typedef struct { s32 t[12][5]; } Lap;
typedef struct { u8 pad0[6]; s8 cnt[12][9]; s8 ord[12][9][6]; } Tab;
extern s32 D_800DA38C[][9];
extern s32 D_800DA3DC;
extern Car D_800E9358[];
extern Lap D_800E9688[];
extern Tab race_order_data;
u8 race_get_view_count(void);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_is_head_to_head_stage(void);
s32 race_get_last_checkpoint_lap(s32);
s32 race_get_last_checkpoint(s32);
s32 race_get_split_number(s32);
s32 race_get_tracked_car_count(void);

void race_note_checkpoint_pass(s32 arg0) {
    s32 k, n, lap, sec, c;

    k = race_get_split_number(arg0);
    if (race_is_arcade() || race_is_super_special_stage()) {
        n = race_get_tracked_car_count();
        lap = race_get_last_checkpoint_lap(arg0);
        sec = race_get_last_checkpoint(arg0);
        if (race_is_arcade()) {
            D_800E9688[arg0].t[lap][k] = D_800DA3DC;
        } else {
            D_800E9358[arg0].t[k] = D_800DA3DC;
        }
        if (arg0 < race_get_view_count() || race_is_head_to_head_stage()) {
            D_800E9358[arg0].unk84 = 0;
            if (race_is_arcade()) {
                D_800DA38C[arg0][k] = D_800DA3DC - D_800E9688[arg0].t[lap][0];
            } else {
                D_800DA38C[arg0][k] = D_800DA3DC;
            }
        }
        if (race_is_head_to_head_stage()) {
            lap = 0;
            sec = k;
        }
        c = race_order_data.cnt[lap][sec];
        D_800E9358[arg0].unk82 = c;
        race_order_data.cnt[lap][sec]++;
        race_order_data.ord[lap][sec][c] = arg0;
        if (c > 0) {
            s32 p = race_order_data.ord[lap][sec][c - 1];
            D_800E9358[p].unk80 = arg0;
            D_800E9358[p].unk83 = 1;
        }
        if (c == n - 1) {
            D_800E9358[arg0].unk80 = -1;
        }
    } else if (arg0 < race_get_view_count()) {
        D_800DA38C[arg0][k] = D_800DA3DC;
    }
}
