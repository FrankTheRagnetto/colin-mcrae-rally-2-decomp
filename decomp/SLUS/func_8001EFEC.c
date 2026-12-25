/* save_has_all_silver_trophies - Says whether every trophy in a player's profile is exactly the second-place one: championship, arcade and rallies at all difficulties. A first-place trophy does not count. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:18; u32 idx:4; u32 b:10; s32 pad[11]; } E;
typedef struct { u32 a:6; u32 b:2; u32 c:8; u32 d:16; u32 e; s32 pad[401]; } B;
extern E D_8004E050[];
extern B D_8004E97C[];
s32 save_has_all_silver_trophies(s32 arg0) {
    B *p;
    if (D_8004E050[arg0].idx == 0xF) {
        return 0;
    }
    p = &D_8004E97C[D_8004E050[arg0].idx];
    if (p->a == 0x2A && p->d == 0xAAAA && p->e == 0xAAAAAAAA && p->b == 2 && p->c == 0xAA) {
        return 1;
    }
    return 0;
}
