/* race_set_view_count - Stores how many views of the race are on screen, one or two. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x670]; u32 low : 2; u32 value : 2; } Game;
extern Game D_8004FE54;

void race_set_view_count(s32 arg0) {
    D_8004FE54.value = arg0;
}
