/* car_reset_tyre_dirt - At the start of a stage carries over the dust on each tyre from earlier stages and clears the splashes; on a restart puts back what they were at that start. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 r[9][4]; } M;
M *car_get_tyre_dirt_record(u8);
void save_mark_profile_changed(s32);
u8 race_get_current_turn(void);
void car_add_tyre_dirt(s32, s32, s32, s32);

void car_reset_tyre_dirt(u8 arg0, u8 arg1, s32 arg2) {
    s32 i, j;
    M *m;

    for (i = 0; i < arg2; i++) {
        m = car_get_tyre_dirt_record(race_get_current_turn() + i);
        if (m != NULL) {
            for (j = 0; j < 4; j++) {
                if (arg0 || arg1) {
                                    m->r[8][j] = m->r[5][j];
                m->r[6][j] = m->r[4][j];
                m->r[7][j] = m->r[3][j];

                } else {
                    m->r[5][j] = m->r[2][j];
                    if (m->r[0][j] > m->r[1][j]) {
                        m->r[3][j] = m->r[0][j];
                    } else {
                        m->r[3][j] = m->r[1][j];
                    }
                    m->r[4][j] = 0;
                                    m->r[8][j] = m->r[5][j];
                m->r[6][j] = m->r[4][j];
                m->r[7][j] = m->r[3][j];

                }
                save_mark_profile_changed(i + race_get_current_turn());
                car_add_tyre_dirt(i, j, 0, 0);
            }
        }
    }
}
