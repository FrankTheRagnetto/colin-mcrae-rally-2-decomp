/* race_set_knockout_rally - Stores in which rally's arena the knockout tournament is run. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x678]; u32 lo : 16; u32 mode16 : 4; u32 hi : 12; } State;
extern State D_8004FE54;

void race_set_knockout_rally(s32 arg0) {
    D_8004FE54.mode16 = arg0;
}
