/* race_get_last_stage - Tells which stage closes a rally: the special stage in every second rally, otherwise the fourth, eighth or tenth depending on difficulty. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
s32 race_get_last_stage(s32 arg0, u8 arg1) {
    if (arg0 & 1) {
        return 0xA;
    }
    switch (arg1) {
    case 0:
        return 3;
    case 1:
        return 7;
    case 2:
        return 9;
    }
    return 0;
}
