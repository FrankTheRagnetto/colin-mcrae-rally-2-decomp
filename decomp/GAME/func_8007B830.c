/* cam_refresh_in_pause - Recalculates a player's camera while the pause menu is open, so a change to the camera settings shows on screen at once. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 pad[8]; u8 unk8[0x30]; s32 unk38, unk3C, unk40, unk44, unk48, unk4C, unk50; } Cam;
extern s16 D_80013140[];
extern Cam D_800DAA54[];
extern s32 D_800DACCC[];
extern u8 D_800DACD4[];
extern Cam D_800DACE4[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void cam_update_player_view(u8);
void cam_update_follow_pose(u8);
s32 cam_get_view_kind(u8);
void cam_place_view();
void *cam_copy_car_pose(void *, u8);
void cam_blend_views(void *, void *, void *, s32);
void cam_copy_view(void *, void *);
#define COS(a) (D_80013140[((a) + 0x400) & 0xFFF] * 4)
#define EASE(x) (0x10000 - ((COS(((x) / 2 << 12) >> 16) + 0x10000) >> 1))

void cam_refresh_in_pause(u8 arg0) {
    s32 m[14];
    u8 i, j;
    Cam *a, *b;

    i = D_800DACD4[arg0] + arg0 * 2;
    j = arg0 * 2 + 1 - D_800DACD4[arg0];
    cam_update_follow_pose(arg0);
    cam_copy_car_pose(m, arg0);
    a = &D_800DAA54[i];
    cam_place_view(a, m);
    if (cam_get_view_kind(arg0) == 8) {
        b = &D_800DAA54[j];
        cam_place_view(b, m);
        cam_blend_views(&D_800DACE4[arg0], a, b,
            0x10000 - math_mul_fixed(EASE(math_div_fixed(D_800DACCC[arg0], 0xF0000)), EASE(math_div_fixed(D_800DACCC[arg0], 0xF0000))));
    } else {
        cam_copy_view(&D_800DACE4[arg0], a);
    }
    cam_update_player_view(arg0);
}
