/* track_get_start_time_of_day - Gives the clock time at the start of the stage, written as hours and minutes (2100 = nine in the evening), used to decide day, night and headlights. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u32 b0 : 20; u32 b20 : 5; u32 b25 : 5; u32 b30 : 2; } Stage;
typedef struct { u8 p[0x66C]; u32 lo : 30; u32 a : 2; u32 b : 2; u32 hi : 30; } S;
extern Stage D_800504C0;
extern S D_8004FE54;
extern u8 D_80049260[][11][2];
extern u8 D_80049328[][3][3];
u8 race_is_arcade(void);
u8 race_has_rival_cars(void);
s32 race_get_difficulty(void);

static inline u8 special(void) {
    u8 mode;
    u8 b;
    s32 c;
    s32 x;

    mode = race_get_game_mode();
    x = race_get_difficulty();
    b = x;
    c = D_800504C0.b20;
    if (b != 0) {
        x = 1;
    }
    if (c == x || b != 0) {
        c = 0;
    }
    return mode == 0 && D_800504C0.b20 == 8 && D_800504C0.b25 == 11;
}

static inline s32 get(s32 a, s32 b, u8 c) {
    return D_80049328[a][b][c] * 100;
}

s32 track_get_start_time_of_day(void) {
    if (race_is_arcade()) {
        if (race_has_rival_cars()) {
            u8 a = D_8004FE54.a;
            u8 b = D_8004FE54.b;
            return D_80049328[a][b][(u8)race_get_difficulty()] * 100;
        }
        {
            S *p = &D_8004FE54;
            return D_80049328[p->a][p->b][0] * 100;
        }
    }
    if (special()) return 0x802;
    return D_80049260[D_800504C0.b20][D_800504C0.b25][0] * 100;
}
