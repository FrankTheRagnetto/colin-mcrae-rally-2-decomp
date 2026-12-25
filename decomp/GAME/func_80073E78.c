/* car_draw_all_aerials - Draws the aerials of every car in one player's picture; skipped for the ghost car, when there are rival cars, and for cars out of sight. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 b[0x54]; } Cam;
typedef struct { u8 pad0[0xB5]; u8 xB5; } Obj;
typedef struct { u8 pad0[0x6E0]; Obj *x6E0; u8 pad6E4[0x14]; Obj *x6F8; u8 pad6FC[0x3BE]; s8 xABA; u8 padABB[0x38]; u8 xAF3[0x29]; u8 xB1C; } Car;
extern s32 *D_800DA4C4[];
extern Car *D_800DA540;
extern Cam D_800DACEC[];
extern Car *D_800DE5D0[];
u8 race_has_rival_cars(void);
void math_get_matrix_position(V *, Cam *);
void gfx_set_line_depth_offset(s32);
void gfx_set_line_blend_mode(s32);
void car_draw_aerial(u8, V *, u8);

void car_draw_all_aerials(s16 *arg0, s16 arg1, s32 arg2) {
    V v[2];
    s32 i, j, mask, t;
    u8 flag, b;

    gfx_set_line_depth_offset(0);
    gfx_set_line_blend_mode(2);
    math_get_matrix_position(v, &D_800DACEC[arg2]);
    i = arg1;
    while (--i >= 0) {
        D_800DA540 = D_800DE5D0[arg0[i]];
        mask = 1 << arg2;
        if (D_800DA540->xB1C == 0 && !race_has_rival_cars() && D_800DA540->xAF3[arg2] == 0) {
            flag = 0;
            if (D_800DA540->x6F8 == 0) {
                flag = (D_800DA540->x6E0->xB5 & mask) != 0;
            } else {
                b = D_800DA540->x6F8->xB5;
                t = b ? b & mask : D_800DA540->x6E0->xB5 & mask;
                if (t) {
                    flag = 1;
                }
            }
            j = *D_800DA4C4[D_800DA540->xABA];
            while (--j >= 0) {
                car_draw_aerial(j, v, flag);
            }
        }
    }
}
