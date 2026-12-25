/* save_set_arcade_trophy - Stores a player's arcade championship trophy for the present group and difficulty, if it is better than the one they had. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u32 b0 : 18; u32 slot : 4; u32 b1 : 10; u8 p[0x2C]; } B;
typedef struct { u32 z : 6, a : 2, b : 2, c : 2, d : 2, e : 2, y : 16; u8 p[0x64C - 4]; } C;
extern B D_8004E050[];
extern C D_8004E97C[];
u8 race_get_difficulty(void);
void save_count_new_trophy(s32);
#define SET(f) if (c->f < n) { c->f = n; save_count_new_trophy(arg0); }

void save_set_arcade_trophy(s32 arg0, s32 arg1, s32 arg2) {
    C *c = &D_8004E97C[D_8004E050[arg0].slot];
    u32 n = 3 - arg2;

    switch (race_get_difficulty()) {
    case 0:
        SET(a)
        break;
    case 1:
        if (arg1 == 0) {
            SET(b)
        } else {
            SET(d)
        }
        break;
    case 2:
        if (arg1 == 0) {
            SET(c)
        } else {
            SET(e)
        }
        break;
    }
}
