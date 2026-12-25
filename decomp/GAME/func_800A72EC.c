/* car_add_tyre_dirt - Adds dust or splash marks to one tyre and decides how all four tyres look: clean, dusty or splashed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a[8]; s32 b[16]; s32 c[8]; s32 d[4]; s32 e[4]; } S;
u8 race_get_current_turn(void);
S *car_get_tyre_dirt_record(u8);
void save_mark_profile_changed(s32);
void car_add_tyre_dirt(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    S *p = car_get_tyre_dirt_record(race_get_current_turn() + arg0);
    if (p != 0) {
        if (p->d[arg1] < 0x3E8) {
            p->d[arg1] += arg2;
        }
        if (p->c[arg1] < 0x3E8) {
            p->c[arg1] += arg3;
        }
        if (p->d[arg1] > p->b[arg1]) {
            p->b[arg1] = p->d[arg1];
        }
        if (p->c[arg1] > p->a[arg1]) {
            p->a[arg1] = p->c[arg1];
        }
        p->e[arg1] = 0;
        for (arg1 = 0; arg1 < 4; arg1++) {
            if (p->d[arg1] > 0x32) {
                p->e[arg1] = 3;
            }
            if (p->c[arg1] > 0x32) {
                p->e[arg1] = 1;
            }
        }
        save_mark_profile_changed(arg0 + race_get_current_turn());
    }
}
