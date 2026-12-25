/* race_is_knockout_human_duel - In the knockout tournament, tells whether both drivers of the current match are real players rather than computer ones. */
typedef int s32; typedef unsigned char u8; typedef signed char s8;
u8 race_get_game_mode(void);
void race_get_knockout_bracket(void);
void race_get_knockout_pair(s32 *, s32 *);
s8 ai_get_computer_driver(u8);

s32 race_is_knockout_human_duel(void) {
    s32 a;
    s32 b;
    s32 t;

    if (race_get_game_mode() != 4) {
        return 0;
    }
    race_get_knockout_bracket();
    race_get_knockout_pair(&a, &b);
    if (a == b) {
        return 0;
    }
    t = ai_get_computer_driver(a);
    if (t == -1 && ai_get_computer_driver(b) == t) {
        return 1;
    }
    return 0;
}
