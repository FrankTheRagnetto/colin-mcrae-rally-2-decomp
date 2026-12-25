/* race_rank_rival_drivers - Adds a random amount of luck to every driver's score, within that driver's own limits, and sorts them to decide the finishing order of the stage. */
typedef signed char s8; typedef int s32;
typedef struct { s8 unk0; s8 max; s8 min; s8 unk3[2]; } Range; /* 5 bytes */
typedef struct { s32 v[4]; } Row;
extern Row D_800E2700[];
extern Range *D_800E2B6C;
s32 race_get_final_split_number();
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 rand(void);

void race_rank_rival_drivers(s32 *arg0) {
    s32 row;
    s32 i;
    s32 min;
    s32 d;

    row = race_get_final_split_number();
    for (i = 0; i < 16; i++) {
        Range *r = D_800E2B6C;
        r += i;
        d = r->max << 0x10;
        min = r->min << 0x10;
        d -= min;
        arg0[i] += math_mul_fixed(math_div_fixed(rand() << 0x10, 0x7FFF0000), d) + min;
    }
    race_sort_ranking(arg0, &D_800E2700[row], 0, ((s32 *)D_800E2700)[-5], 1);
}
