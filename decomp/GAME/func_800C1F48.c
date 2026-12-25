/* snd_update_player_engine - Each tick sets a car's engine sound from its revs, speed, gear and engine load, with a different mix for some camera views. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { s32 f0, f4, f8, fC, f10; s8 f14, f15; } Snd;
typedef struct {
    u8 p0[0x72C]; s32 f72C, f730, f734, f738, f73C, f740, f744, f748, f74C, f750, f754, f758, f75C, f760;
    u8 p1[0xABE - 0x764]; s8 fABE;
} Car;
extern s32 D_800D7980;
extern s32 D_800D7984;
extern s32 D_800D7988;
extern s32 D_800D798C;
extern s32 D_800D7990;
extern s32 D_800D7994;
extern s32 D_800D79AC;
extern Car *D_800DE5D0[];
extern s32 D_800E1C54[];
extern s32 D_800E1C5C[];
extern s32 D_800E1C74[];
extern s32 D_800E1CEC[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 snd_play_effect(s32, s32);
u8 snd_is_playing(s32);
s32 cam_get_view_kind(u8);
void snd_mix_engine(Snd *, s32, s32);
u8 snd_is_simple_mix(void);

void snd_update_player_engine(s32 arg0, s32 arg1) {
    Snd s;
    Car *car;
    s32 v, x, y, k;

    if (cam_get_view_kind(arg1) == 1 || cam_get_view_kind(arg1) == 2 || cam_get_view_kind(arg1) == 3) {
        D_800D7980 = 0xCCCC;
        D_800D7984 = 0x6666;
        D_800D7988 = 0xC000;
        D_800D798C = 0x6000;
        D_800D7990 = 0x10000;
        D_800D7994 = 0x9999;
        D_800D79AC = 0x10000;
    } else {
        D_800D7980 = 0x6666;
        D_800D7984 = 0xCCCC;
        D_800D7988 = 0x6000;
        D_800D798C = 0xC000;
        D_800D7990 = 0x9999;
        D_800D7994 = 0x10000;
        D_800D79AC = 0x20000;
    }
    car = D_800DE5D0[arg0];
    if (!snd_is_playing(D_800E1C54[arg0])) {
        D_800E1C54[arg0] = snd_play_effect(D_800E1CEC[arg0] + 2, 0);
    }
    if (!snd_is_playing(D_800E1C5C[arg0])) {
        D_800E1C5C[arg0] = snd_play_effect(D_800E1CEC[arg0] + 3, 0);
    }
    if (!snd_is_simple_mix()) {
        if (!snd_is_playing(D_800E1C74[arg0])) {
            D_800E1C74[arg0] = snd_play_effect(D_800E1CEC[arg0] + 4, 0);
        }
    }
    v = math_mul_fixed(math_mul_fixed(car->f760, car->f74C), 0x19640000);
    x = v >> 16;
    if (x < 2000) x = 2000;
    if (x > 8500) x = 8500;
    s.f4 = x;
    x = (v >> 16) + 2000;
    if (x < 2000) x = 2000;
    if (x > 8500) x = 8500;
    y = math_div_fixed(math_mul_fixed(car->f72C, 0x431168), 0x9EF9) >> 16;
    if (y < 0) y = 0;
    if (y > 260) y = 260;
    v = math_div_fixed(math_mul_fixed(car->f750, 0x640000), car->f73C);
    k = 0x640000;
    if (v < 0x50000) k = 0;
    s.f0 = x;
    s.f8 = y;
    s.fC = car->fABE;
    s.f14 = 0;
    s.f15 = 0;
    s.f10 = k >> 16;
    snd_mix_engine(&s, arg0, arg1);
}
