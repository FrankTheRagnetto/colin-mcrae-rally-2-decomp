/* save_set_player_camera_record - Stores a whole set of adjustable chase camera values for a player and marks the profile as changed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 v[5]; } S;
typedef struct { u8 p0[0xC]; u32 f0 : 1, f1 : 1, f2 : 30; u8 p1[0xB0 - 0x10]; S s; } A;
typedef struct { u32 b0 : 18; u32 slot : 4; u32 b1 : 10; u8 p[0x2C]; } B;
typedef struct { u8 p[0x630]; S s; u8 q[8]; } C;
extern A D_8004DA28[];
extern B D_8004E050[];
extern C D_8004E354[];
u8 race_get_game_mode(void);
void save_mark_profile_changed(s32);

void save_set_player_camera_record(u8 arg0, S *arg1) {
    s32 s;

    if (race_get_game_mode() == 4) {
        D_8004DA28[arg0].s = *arg1;
        D_8004DA28[arg0].f1 = 1;
    } else {
        s = D_8004E050[arg0].slot;
        if (s != 0xF) {
            D_8004E354[s].s = *arg1;
            save_mark_profile_changed(arg0);
        }
    }
}
