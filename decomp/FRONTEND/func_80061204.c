/* race_set_saved_laps - Remembers the number of laps chosen in the arcade race options for the next time. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x1C]; u32 low : 1; u32 value : 5; } Game;
extern Game D_8004C64C;

void race_set_saved_laps(s32 arg0) {
    D_8004C64C.value = arg0;
}
