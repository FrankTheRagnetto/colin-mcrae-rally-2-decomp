/* race_record_split_times - When a driver passes a checkpoint, enters the time into that split's ranking, for each driver on the stage who has not finished yet. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { s8 n[8]; s8 list[8][2]; } Grid;
extern u8 D_800E2B70[];
extern Grid D_800E2B7C;
extern s8 race_hold_head_to_head_pairs[][2];
u8 race_is_head_to_head_stage(void);
void race_record_driver_split(s32, s32);

void race_record_split_times(s32 arg0) {
    s32 i, j;

    if (race_is_head_to_head_stage()) {
        for (i = 0; i < 2; i++) {
            j = 1 - i;
            if (D_800E2B70[j] == 0) {
                race_record_driver_split(j, race_hold_head_to_head_pairs[arg0][j]);
            }
        }
    } else {
        for (j = 0; j < D_800E2B7C.n[arg0]; j++) {
            if (D_800E2B70[j] == 0) {
                race_record_driver_split(j, D_800E2B7C.list[arg0][j]);
            }
        }
    }
}
