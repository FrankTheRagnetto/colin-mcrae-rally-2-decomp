/* cam_update_player_view - Works out each player's camera every tick, including the smooth glide of about half a second when changing from one view to another. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 p0, mode; s32 p8[10]; s32 y; s32 p34[8]; } Cam;
extern s16 D_80013140[];
extern s32 D_800D6EC0;
extern u8 D_800DAA40[];
extern s16 D_800DAA44[];
extern Cam D_800DAA54[];
extern Cam D_800DABA4[];
extern s32 D_800DAC4C[];
extern s32 D_800DACC4[];
extern s32 D_800DACCC[];
extern u8 D_800DACD4[];
extern u8 D_800DACE0[];
extern Cam D_800DACE4[];
void cam_update_follow_pose(u8);
void cam_move_view(Cam *);
void cam_hide_cockpit(Cam *, Cam *);
void cam_enter_view(Cam *, Cam *);
void cam_finish_leaving_view(Cam *);
void cam_blend_views(Cam *, Cam *, Cam *, s32);
void cam_copy_view(Cam *, Cam *);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);
#define SIN(a) (D_80013140[(((a) * 0x1000) >> 16) & 0xFFF] * 4)
#define COS(a) (D_80013140[((((a) * 0x1000) >> 16) + 0x400) & 0xFFF] * 4)
#define EASE(r) (0x10000 - ((COS((r) / 2) + 0x10000) >> 1))

void cam_update_player_view(u8 p) {
    u8 a, b, c, d;
    u8 cur, oth;
    s32 t, u0, u1, u2, u3, u4, u5, u6, u7, u8, u9;

    cur = p * 2 + D_800DACD4[p];
    oth = p * 2 + 1 - D_800DACD4[p];
    if (D_800DAC4C[p] != 0) {
        if (D_800DAC4C[p] == 1) {
            D_800DACC4[p] += 0xCCC;
            if (D_800DACC4[p] > 0xFFFF) {
                D_800DAC4C[p] = 2;
                D_800DACC4[p] = 0x10000;
            }
        } else if (D_800DAC4C[p] == 3) {
            D_800DACC4[p] -= 0xCCC;
            if (D_800DACC4[p] <= 0) {
                D_800DAC4C[p] = 0;
                D_800DACC4[p] = 0;
            }
        }
        D_800DAA44[p] += 0x44;
        if (D_800DAA44[p] >= 0x1000) D_800DAA44[p] -= 0x1000;
    }
    cam_update_follow_pose(p);
    cam_copy_view(&D_800DABA4[p], D_800DACCC[p] >= 0 ? &D_800DACE4[p] : &D_800DAA54[cur]);
    cam_move_view(&D_800DAA54[cur]);
    D_800DACE0[p] = D_800DAA40[p];
    D_800DAA40[p] = 0;
    if (D_800DACCC[p] >= 0) {
        cam_move_view(&D_800DAA54[oth]);
        if (D_800DACCC[p] - D_800D6EC0 > 0) {
            a = 0;
            if (D_800DAA54[cur].mode == 4 || D_800DAA54[cur].mode == 5 || D_800DAA54[cur].mode == 10) a = 1;
            b = D_800DAA54[cur].mode == 1 || D_800DAA54[cur].mode == 2;
            c = 0;
            if (D_800DAA54[oth].mode == 4 || D_800DAA54[oth].mode == 5 || D_800DAA54[oth].mode == 10) c = 1;
            d = D_800DAA54[oth].mode == 1 || D_800DAA54[oth].mode == 2;
            t = 0x10000 - math_mul_fixed(EASE(math_div_fixed(D_800DACCC[p], 0xF0000)), EASE(math_div_fixed(D_800DACCC[p], 0xF0000)));
            cam_blend_views(&D_800DACE4[p], &D_800DAA54[cur], &D_800DAA54[oth], t);
            if ((a && d) || (b && c)) {
                D_800DACE4[p].y += math_mul_fixed(D_80013140[(t / 2 >> 4) & 0xFFF] * 4, 0x10000);
            }
            D_800DACE4[p].mode = 8;
        } else {
            cam_hide_cockpit(&D_800DAA54[cur], &D_800DAA54[oth]);
            cam_enter_view(&D_800DAA54[oth], &D_800DAA54[cur]);
            cam_finish_leaving_view(&D_800DAA54[cur]);
            cam_copy_view(&D_800DACE4[p], &D_800DAA54[oth]);
            D_800DACD4[p] = 1 - D_800DACD4[p];
        }
        D_800DACCC[p] -= D_800D6EC0;
    } else {
        cam_copy_view(&D_800DACE4[p], &D_800DAA54[cur]);
if (p >> 8) { u0 = D_800DACC4[0]; u1 = D_800DACC4[1]; u2 = D_800DACC4[2]; u3 = D_800DACC4[3]; u4 = D_800DACC4[4]; u5 = D_800DACC4[5]; u6 = D_800DACC4[6]; u7 = D_800DACC4[7]; u8 = D_800DACC4[8]; u9 = D_800DACC4[9]; cam_update_follow_pose(1); if (D_800DACC4[0]) cam_update_follow_pose(2); D_800D6EC0 = u0 + u1 + u2 + u3 + u4 + u5 + u6 + u7 + u8 + u9; }
    }
}
