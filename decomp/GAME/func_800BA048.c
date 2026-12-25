/* race_record_knockout_result - Enters the result of a knockout duel: both times and the winner, then moves on to the next duel and puts winners into the next round. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 5; u32 b : 6; u32 mode : 2; u32 c : 19; s32 unk4, unk8; } R;
typedef struct { u32 a : 10; u32 set : 1; u32 b : 21; s32 x, y; } M;
typedef struct { u32 a : 3; u32 type : 3; u32 b : 6; u32 n : 4; u32 c : 6; u32 done : 1; u32 d : 9; M m1[1]; M m2[2]; M m4[4]; M m8[8]; } T;
s8 ai_get_computer_driver(u8);
T *race_get_knockout_bracket(void);
void race_get_knockout_pair(s32 *, s32 *);
void race_store_knockout_times(s32, s32);
void race_fill_next_knockout_round();
s8 race_get_collision_loser(void);
s32 race_get_finish_time(s32);
R *race_get_knockout_match(void);
u8 race_has_knockout_bye(R *);
void race_get_knockout_planned_times(s32, s32, s32 *, s32 *);

void race_record_knockout_result(void) {
    T *t = race_get_knockout_bracket();
    s32 a, b, x, y;

    race_get_knockout_pair(&a, &b);
    if (ai_get_computer_driver(a) == -1 || ai_get_computer_driver(b) == -1) {
        if (ai_get_computer_driver(a) == -1) {
            x = race_get_finish_time(0);
            y = race_get_finish_time(1);
        } else {
            y = race_get_finish_time(0);
            x = race_get_finish_time(1);
        }
    } else {
        race_get_knockout_planned_times(a, b, &x, &y);
    }
    if (race_has_knockout_bye(race_get_knockout_match())) {
        race_get_knockout_match()->unk4 = 0;
        race_get_knockout_match()->unk8 = 0;
        if (race_get_knockout_match()->a == 0x1F) {
            race_get_knockout_match()->mode = 2;
        } else {
            race_get_knockout_match()->mode = 1;
        }
    } else {
        race_store_knockout_times(x, y);
    }
    if (race_get_collision_loser() != -1) {
        race_get_knockout_match()->mode = 2 - race_get_collision_loser();
    }
    t->n++;
    switch (t->type) {
    case 1:
        t->m8[t->n - 1].set = 1;
        if (t->n >= 8) {
            t->done = 1;
        }
        break;
    case 2:
        t->m4[t->n - 1].set = 1;
        if (t->n >= 4) {
            t->done = 1;
        }
        break;
    case 3:
        t->m2[t->n - 1].set = 1;
        if (t->n >= 2) {
            t->done = 1;
        }
        break;
    case 4:
        t->done = 1;
        t->m1[0].set = 1;
        break;
    }
    race_fill_next_knockout_round();
}
