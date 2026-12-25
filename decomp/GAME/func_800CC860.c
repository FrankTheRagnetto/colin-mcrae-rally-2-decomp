/* race_get_stage_finisher - Tells which competitor holds a given place at the finish of the stage. */
typedef signed char s8; typedef int s32;
extern s8 D_800E26EC[];
s32 race_get_final_split_number(void);

s8 race_get_stage_finisher(s32 arg0) {
    s32 n = race_get_final_split_number();
    s8 *base = D_800E26EC;
    s8 *p;

    p = &base[arg0 + n * 16];
    return p[0x14];
}
