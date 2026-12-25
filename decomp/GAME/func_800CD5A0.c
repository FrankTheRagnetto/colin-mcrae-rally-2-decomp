/* trk_update_car_route_position - Follows one car along the road: moves its route point forward or back as it drives, and finds the nearest point again if it has lost its place. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u32 idx; s32 x4, x8, xC, x10; u16 x14, x16; } St;
typedef struct { u8 pad0[0x2A4]; V pos; u8 pad2B0[0x80A]; s8 xABA; } Car;
extern u8 D_800E2BA8;
extern s32 D_800E2BAC;
extern s32 D_800E2BB0;
extern u32 D_800E2BE4[];
extern u16 D_800E2BEC[];
extern u16 D_800E2BF0[];
extern u32 D_800E2BF4[];
extern St D_800E2C00[];
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
u8 race_get_view_count(void);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_is_head_to_head_stage(void);
void trk_compute_route_direction(V *, s32);
void trk_get_route_point_position(s32, V *);
void trk_update_route_fraction(Car *, St *);

#define ABS(a) ((a) < 0 ? -(a) : (a))
#define FAR(d) (ABS((d).x) > 0x640000 || ABS((d).z) > 0x640000)

void trk_update_car_route_position(Car *arg0) {
    V n1, n2, d, p, t;
    St *st;
    s32 prev = 0;
    s32 i, n, dist, len;
    u32 idx;
    u8 ok;

    n = arg0->xABA;
    st = &D_800E2C00[n];
    if (D_800E2BAC != 0) {
        if (n < race_get_view_count() && !race_is_super_special_stage() && !race_is_arcade()) {
            s32 k = arg0->xABA;
            for (i = 0; i < 25; i++) {
                trk_get_route_point_position(D_800E2BF0[k], &p);
                p.x -= arg0->pos.x;
                p.y -= arg0->pos.y;
                p.z -= arg0->pos.z;
                p.y = 0;
                math_scale_vector(&t, &p, 0x28F);
                dist = math_dot_product(&t, &t);
                if (D_800E2BE4[k] >= dist || D_800E2BF0[k] == D_800E2BEC[k]) {
                    D_800E2BE4[k] = dist;
                    D_800E2BEC[k] = D_800E2BF0[k];
                }
                D_800E2BF0[k]++;
                if (D_800E2BF0[k] == D_800E2BB0) {
                    D_800E2BF0[k] = 0;
                }
            }
            D_800E2BF4[k]++;
            if (D_800E2BF4[k] > 25) {
                st->idx = D_800E2BEC[k];
                D_800E2BF4[k] = 0;
            }
        }
        st->x14 = st->idx;
        idx = st->idx;
        trk_get_route_point_position(idx, &d);
        d.x -= arg0->pos.x;
        d.y -= arg0->pos.y;
        d.z -= arg0->pos.z;
        d.y = 0;
        if (FAR(d)) {
            d.x /= 512;
            d.z /= 512;
        }
        math_divide_vector(&d, &d, math_vector_length(&d));
        trk_compute_route_direction(&n1, idx);
        if (math_dot_product(&n1, &d) < 0) {
            if (D_800E2BA8 != 0) {
                if (idx < D_800E2BAC - 1) {
                    st->idx++;
                    st->x14++;
                } else {
                    st->idx = 0;
                    st->x14 = 0;
                }
                st->x8++;
            } else if (idx < D_800E2BB0 - 1) {
                st->idx++;
                st->x14++;
                st->x8++;
            } else {
                st->x8 = D_800E2BAC + 1;
                st->x14++;
            }
            st->xC = 0;
            if (arg0->xABA < race_get_view_count() && !race_is_head_to_head_stage()) {
                D_800E2BF4[arg0->xABA] = 0;
            }
        } else {
            ok = 1;
            if (D_800E2BA8 != 0) {
                if (idx == 0) {
                    prev = D_800E2BAC - 1;
                } else {
                    prev = idx - 1;
                }
            } else {
                if (idx == 0) {
                    ok = 0;
                } else {
                    prev = idx - 1;
                }
            }
            if (ok) {
                trk_get_route_point_position(prev, &d);
                d.x -= arg0->pos.x;
                d.y -= arg0->pos.y;
                d.z -= arg0->pos.z;
                d.y = 0;
                if (FAR(d)) {
                    d.x /= 512;
                    d.z /= 512;
                }
                math_divide_vector(&d, &d, math_vector_length(&d));
                trk_compute_route_direction(&n2, prev);
                if (math_dot_product(&n2, &d) > 0) {
                    st->idx = prev;
                    st->x14 = prev;
if (D_800E2BA8 != 0) st->x8--; else st->x8 = (prev != D_800E2BAC - 2) ? st->x8 - 1 : prev;
                    trk_get_route_point_position(idx, &d);
                    trk_get_route_point_position(prev, &p);
                    d.x -= p.x;
                    d.y -= p.y;
                    d.z -= p.z;
                    d.y = 0;
                    if (FAR(d)) {
                        d.x /= 512;
                        d.z /= 512;
                        len = math_vector_length(&d) << 9;
                    } else {
                        len = math_vector_length(&d);
                    }
                    st->xC += len;
                }
            }
        }
        trk_update_route_fraction(arg0, st);
    }
}
