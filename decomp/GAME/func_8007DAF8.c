/* cam_follow_trackside - Runs a trackside camera for one tick: waits until the car comes in range, then follows it, turning, zooming and sliding at speeds that differ when the car approaches or goes away. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s16 a; s16 k; u8 p4[0x24]; s32 x, y, z; u8 p34[0xC]; s32 f40; u8 p44[8]; s32 f4C, f50; u8 p54[0xC]; s32 f60, f64, f68; } E;
extern u8 D_800DADA8[];
extern s32 D_800DADD4[];
extern s32 D_800DADE4[];
extern s32 D_800DAE04[];
extern s32 D_800DAE14[];
extern s32 D_800DAEB4[];
extern E *D_800DAEC4;
void math_get_matrix_position(void *, void *);
void cam_aim_trackside_at_car(u8 *, void *);
void cam_move_trackside_aim(u8 *, s32);
void cam_move_trackside_zoom(u8 *, s32);
void cam_slide_trackside(u8 *, s32);
void cam_build_trackside_view(u8 *, void *);
void cam_update_on_car_view(u8 *, void *, s32);
s32 math_get_vector_length(V *);
s32 math_mul_fixed(s32, s32);
u8 *car_get(s32);

void cam_follow_trackside(u8 *arg0, void *arg1) {
    V d;
    V p;
    u8 i;
    E *e = &D_800DAEC4[D_800DAEB4[i = arg0[0]]];
    s32 dist, a, b, f;
    u8 *c;
    u16 k;

    k = e->k;
    if ((u32)((u16)k - 0x3F5) < 0x16) goto in;
    if ((s16)k < -0x3F5) if ((s16)k >= -0x40B) {
in:
        c = car_get(arg0[2]);
        f = 0;
        if (c[0xB1A] != 0 || c[0xAF1] != 0) f = 1;
        cam_update_on_car_view(arg0, arg1, f);
        return;
    }
    math_get_matrix_position(&p, arg1);
    d.x = e->x - p.x;
    d.y = e->y - p.y;
    d.z = e->z - p.z;
    dist = math_get_vector_length(&d);
    if (D_800DADA8[i] != 0) {
        if (dist < D_800DADD4[i]) {
            a = e->f4C;
            b = e->f64;
        } else {
            a = e->f50;
            b = e->f68;
        }
        D_800DADE4[i] = math_mul_fixed(a, 0x3333) + math_mul_fixed(D_800DADE4[i], 0xCCCC);
        D_800DAE14[i] = math_mul_fixed(b, 0x3333) + math_mul_fixed(D_800DAE14[i], 0xCCCC);
        D_800DAE04[i] = math_mul_fixed(e->f60, 0x1999) + math_mul_fixed(D_800DAE04[i], 0xE666);
        cam_aim_trackside_at_car(arg0, arg1);
        cam_move_trackside_aim(arg0, D_800DADE4[i]);
        cam_move_trackside_zoom(arg0, D_800DAE14[i]);
        cam_slide_trackside(arg0, D_800DAE04[i]);
    } else if (dist < e->f40) {
        D_800DADA8[i] = 1;
    }
    cam_build_trackside_view(arg0, arg1);
}
