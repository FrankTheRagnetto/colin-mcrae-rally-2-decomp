/* race_set_knockout_unused_number - Stores a small number (0 to 7) in the knockout tournament settings; the tournament menu always sets it to 1. What it is for was not found. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x678]; u32 low : 6; u32 value : 3; } Game;
extern Game D_8004FE54;

void race_set_knockout_unused_number(s32 arg0) {
    D_8004FE54.value = arg0;
}
