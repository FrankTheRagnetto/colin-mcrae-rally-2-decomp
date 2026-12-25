/* race_set_challenge_cpu_level - Stores how good the computer drivers are in the knock-out challenge; zero means there are none, only human players. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x14]; u32 lo : 20; u32 mode20 : 3; u32 hi : 9; } Config;
extern Config D_8004C64C;

void race_set_challenge_cpu_level(s32 arg0) {
    D_8004C64C.mode20 = arg0;
}
