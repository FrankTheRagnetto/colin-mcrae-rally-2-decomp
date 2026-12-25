/* race_is_knockout_side_human - Tells whether the first or second driver of a knockout match is a human player; an empty place counts as no. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8; typedef signed char s8;
typedef struct { u32 a : 5; u32 b : 5; u32 hi : 22; } S;
s8 ai_get_computer_driver(u8);

s32 race_is_knockout_side_human(S *arg0, s32 arg1) {
    s32 id;

    if (arg1 == 0) {
        id = arg0->a;
    } else {
        id = arg0->b;
    }
    if (id != 0x1F) {
        return ai_get_computer_driver(id) == -1;
    }
    return 0;
}
