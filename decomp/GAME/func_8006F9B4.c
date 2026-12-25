/* race_record_finish - Records that a car has finished: its final time and, in races with several cars, its place in the finishing order. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { s32 now; s32 unk4; s32 at[6]; s8 unk20[2]; s8 on[6]; } T;
typedef struct { s8 a[0x2FA]; s8 ord[6]; s8 pos[6]; s8 n; } R;
extern T D_800DA3DC;
extern R race_order_data;
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);

void race_record_finish(s32 arg0) {
    D_800DA3DC.on[arg0] = 1;
    D_800DA3DC.at[arg0] = D_800DA3DC.now;
    if (race_is_arcade() || race_is_super_special_stage()) {
        race_order_data.ord[race_order_data.n] = arg0;
        race_order_data.pos[arg0] = race_order_data.n;
        race_order_data.n++;
    }
}
