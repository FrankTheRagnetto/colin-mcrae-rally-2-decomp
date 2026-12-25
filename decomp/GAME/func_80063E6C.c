/* menu_open_custom_camera - Opens the pause page for the adjustable chase camera: reads the player's present height, distance, follow delay and tilt, keeps a copy in case of cancel, and sets the sliders. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[0x12]; u8 n, v; } It;
typedef struct { u8 h[8]; It it[8]; } M;
typedef struct { s32 w[5]; } S5;
typedef struct { s32 x, y, z; } V;
extern u8 D_800D6B78;
extern V D_800D6B7C;
extern S5 D_800DA20C;
extern S5 D_800DA22C;
extern s32 D_800DA250;
extern s16 D_800DA254;
extern V D_800DA25C;
extern s32 D_800DA268;
extern s16 D_800DA26C;
extern s8 D_800DA26E;
s32 math_div_fixed(s32, s32);
S5 *save_get_player_custom_camera(u8);
u8 race_get_current_turn(void);
void cam_get_custom_offset(V *, u8);
s16 cam_get_custom_tilt(u8);
s32 cam_get_custom_follow_time(u8);


void menu_open_custom_camera(M *arg0) {
    s32 e, a, b, c, d;

    D_800DA20C = *save_get_player_custom_camera(D_800D6B78 + race_get_current_turn());
    D_800DA22C = D_800DA20C;
    cam_get_custom_offset(&D_800D6B7C, D_800D6B78);
    D_800DA250 = cam_get_custom_follow_time(D_800D6B78);
    D_800DA254 = cam_get_custom_tilt(D_800D6B78);
    D_800DA25C = D_800D6B7C;
    D_800DA26C = D_800DA254;
    D_800DA268 = D_800DA250;
    a = math_div_fixed((D_800DA268 - 0x80000) * (arg0->it[2].n - 1), 0x80000);
    b = math_div_fixed(D_800DA26C * (arg0->it[3].n - 1), 0x11C);
    c = math_div_fixed((D_800DA25C.y - 0x13333) * (arg0->it[0].n - 1), 0xCCCD);
    d = math_div_fixed((D_800DA25C.z - 0x50000) * (arg0->it[1].n - 1), 0x50000);
    e = a + 0x8000;
    e >>= 16;
    b += 0x8000;
    b >>= 16;
    c += 0x8000;
    c >>= 16;
    d += 0x8000;
    d >>= 16;
    arg0->it[2].v = e;
    arg0->it[3].v = b;
    arg0->it[0].v = c;
    arg0->it[1].v = d;
    D_800DA26E = 1;
}
