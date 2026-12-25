/* race_is_knockout_winner_human - Tells whether a knockout match was won by a human player. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:5; u32 b:5; u32 c:1; u32 d:2; u32 e:19; } Pair;
s8 ai_get_computer_driver(u8);

s32 race_is_knockout_winner_human(Pair *arg0) {
    if (ai_get_computer_driver(arg0->a) == -1 && arg0->d == 1) {
        return 1;
    }
    if (ai_get_computer_driver(arg0->b) == -1 && arg0->d == 2) {
        return 1;
    }
    return 0;
}
