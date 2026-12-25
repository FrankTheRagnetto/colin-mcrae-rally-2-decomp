/* race_store_knockout_times - Writes the two drivers' times into the current knockout duel and marks the faster one as winner; on an exact tie the second driver wins. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u32 lo : 11; u32 win : 2; u32 hi : 19; u32 a, b; } Res;
typedef struct { u8 p[0x678]; u32 b0 : 3; u32 mode : 3; u32 b6 : 6; u32 n : 4; u32 b16 : 16; Res fin; Res semi[2]; Res quart[4]; Res first[8]; } S;
extern S D_8004FE54;
void race_store_knockout_times(u32 arg0, u32 arg1) {
    switch (D_8004FE54.mode) {
    case 1:
        D_8004FE54.first[D_8004FE54.n].a = arg0;
        D_8004FE54.first[D_8004FE54.n].b = arg1;
        if (arg0 < arg1) D_8004FE54.first[D_8004FE54.n].win = 1;
        else D_8004FE54.first[D_8004FE54.n].win = 2;
        break;
    case 2:
        D_8004FE54.quart[D_8004FE54.n].a = arg0;
        D_8004FE54.quart[D_8004FE54.n].b = arg1;
        if (arg0 < arg1) D_8004FE54.quart[D_8004FE54.n].win = 1;
        else D_8004FE54.quart[D_8004FE54.n].win = 2;
        break;
    case 3:
        D_8004FE54.semi[D_8004FE54.n].a = arg0;
        D_8004FE54.semi[D_8004FE54.n].b = arg1;
        if (arg0 < arg1) D_8004FE54.semi[D_8004FE54.n].win = 1;
        else D_8004FE54.semi[D_8004FE54.n].win = 2;
        break;
    case 4:
        D_8004FE54.fin.a = arg0;
        D_8004FE54.fin.b = arg1;
        if (arg0 < arg1) D_8004FE54.fin.win = 1;
        else D_8004FE54.fin.win = 2;
        break;
    }
}
