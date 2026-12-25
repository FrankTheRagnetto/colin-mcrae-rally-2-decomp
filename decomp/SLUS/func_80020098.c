/* race_get_knockout_pair - Tells which two drivers meet in the current duel of the knockout tournament. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:5; u32 b:5; u32 c:22; s32 d, e; } Pair;
typedef struct {
    u8 p0[0x678];
    u32 lo:3; u32 kind:3; u32 mid:6; u32 idx:4; u32 hi:16;
    Pair one;
    Pair two[2];
    Pair four[4];
    Pair eight[8];
} Save;
extern Save D_8004FE54;

void race_get_knockout_pair(s32 *arg0, s32 *arg1) {
    switch (D_8004FE54.kind) {
    case 1:
        *arg0 = D_8004FE54.eight[D_8004FE54.idx].a;
        *arg1 = D_8004FE54.eight[D_8004FE54.idx].b;
        break;
    case 2:
        *arg0 = D_8004FE54.four[D_8004FE54.idx].a;
        *arg1 = D_8004FE54.four[D_8004FE54.idx].b;
        break;
    case 3:
        *arg0 = D_8004FE54.two[D_8004FE54.idx].a;
        *arg1 = D_8004FE54.two[D_8004FE54.idx].b;
        break;
    case 4:
        *arg0 = D_8004FE54.one.a;
        *arg1 = D_8004FE54.one.b;
        break;
    }
}
