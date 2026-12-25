/* trk_update_route_fraction - Works out how far a car has got between the last route point it passed and the next one, as a share from 0 to 1; stays at zero on lap stages. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 pad0[0x2A4]; Vec pos; } Car;
typedef struct { s32 idx; s32 unk4; s32 unk8; s32 unkC; s32 unk10; } Seg;
u8 trk_is_loop_stage(Car *);
void trk_compute_route_direction(Vec *, s32);
void trk_get_route_point_position(s32, Vec *);
s32 math_dot_product(Vec *, Vec *);
s32 math_div_fixed(s32, s32);

void trk_update_route_fraction(Car *arg0, Seg *arg1) {
    Vec d;
    Vec dir;
    Vec a;
    Vec b;
    s32 r;
    s32 t;

    r = 0;
    if (trk_is_loop_stage(arg0) == 0 && arg1->idx != 0) {
        trk_compute_route_direction(&dir, arg1->idx - 1);
        trk_get_route_point_position(arg1->idx, &a);
        trk_get_route_point_position(arg1->idx - 1, &b);
        d.x = a.x - b.x;
        d.y = a.y - b.y;
        d.z = a.z - b.z;
        t = math_dot_product(&d, &dir);
        d.x = arg0->pos.x - b.x;
        d.y = arg0->pos.y - b.y;
        d.z = arg0->pos.z - b.z;
        r = math_div_fixed(math_dot_product(&d, &dir), t);
    }
    arg1->unk10 = r;
}
