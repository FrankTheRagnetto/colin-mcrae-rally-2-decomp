/* save_read_player_custom_camera - Copies out a player's saved adjustable chase camera: its position, tilt and follow speed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { V pos; u16 uC; s32 u10; u8 p[0xC4 - 0x14]; } A;
typedef struct { u32 b0 : 18; u32 slot : 4; u32 b1 : 10; u8 p[0x2C]; } B;
typedef struct { A a; u8 p[0x64C - 0xC4]; } C;
extern A D_8004DAD8[];
extern B D_8004E050[];
extern C D_8004E984[];
u8 race_get_game_mode(void);

static inline A *get(u8 id) {
    s32 s;

    if (race_get_game_mode() == 4) {
        return &D_8004DAD8[id];
    }
    s = D_8004E050[id].slot;
    if (s != 0xF) {
        return &D_8004E984[s].a;
    }
    return NULL;
}

void save_read_player_custom_camera(V *arg0, u16 *arg1, s32 *arg2, s32 arg3) {
    *arg0 = get(arg3)->pos;
    *arg1 = get(arg3)->uC;
    *arg2 = get(arg3)->u10;
}
