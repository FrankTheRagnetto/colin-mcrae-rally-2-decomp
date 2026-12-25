/* car_set_tyre_picture - Chooses the picture shown on one wheel: clean, dusty or splashed tyre, or a separate picture when the wheel is seen from its other side. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p0[0x10]; void *q; u8 p1[0xA0]; u8 fB4; } A;
typedef struct { s32 a; u16 *v; } E;
extern u16 *D_800D8F70[];
u8 race_get_view_count(void);
s32 car_get_tyre_look(s32, s32);

void car_set_tyre_picture(s32 arg0, A *arg1, s32 arg2, u8 arg3) {
    s32 r;
    u16 c, a, b;
    E *e;

    if (arg1 != NULL && arg1->fB4 == 0 && arg1->q != NULL) {
        e = arg1->q;
        c = D_800D8F70[arg0][3];
        r = arg0 < race_get_view_count() ? car_get_tyre_look(arg0, arg2) : 0;
        if (r == 0) {
            a = D_800D8F70[arg0][0];
            b = D_800D8F70[arg0][4];
        } else if (r == 3) {
            a = D_800D8F70[arg0][2];
            b = D_800D8F70[arg0][6];
        } else {
            a = D_800D8F70[arg0][1];
            b = D_800D8F70[arg0][5];
        }
        if (arg3) {
            e->v[5] = c;
            e->v[3] = c;
            e->v[11] = c;
            e->v[13] = c;
        } else {
            e->v[5] = a;
            e->v[3] = a;
            e->v[11] = a;
            e->v[13] = a;
        }
        e->v[1] = b;
        e->v[7] = b;
        e->v[9] = b;
    }
}
