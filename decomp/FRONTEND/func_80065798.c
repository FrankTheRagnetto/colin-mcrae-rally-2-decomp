/* race_set_arcade_level - Stores which of the three arcade groups of races was chosen in the menu. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x66C]; u32 lo : 25; u32 level : 5; u32 hi : 2; } State;
extern State D_8004FE54;

void race_set_arcade_level(s32 arg0) {
    D_8004FE54.hi = arg0;
}
