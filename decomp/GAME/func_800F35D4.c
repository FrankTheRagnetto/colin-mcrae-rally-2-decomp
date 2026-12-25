/* gfx_choose_detailed_cars - In races with rivals, chooses for each view which cars get their full model: the player's car and the two nearest ones in sight within 150 metres; the others get the simpler one. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 f0; s16 w, h; } Scr;
typedef struct { u8 m[0x54]; } Cam;
typedef struct { u8 p[0x78]; V3 dir; } View;
typedef struct { u8 p0[0x2A4]; V3 pos; u8 p1[0x70C - 0x2B0]; s32 len; } Car;
extern Scr *D_80049A00;
extern Cam D_800DACEC[];
extern View *D_800DAD94[];
extern s16 D_800DE868;
s32 math_mul_fixed(s32, s32);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_vector_length(V3 *);
void gfx_project_point(s32 *, V3 *);
u8 race_has_rival_cars(void);
void math_get_matrix_position(V3 *, Cam *);
void math_get_matrix_y_axis(V3 *, V3 *);
s32 func_8003E284(s32);
void car_set_detail_level(s32, u8);
Car *car_get(s32);
s32 gfx_is_split_screen(void);

void gfx_choose_detailed_cars(u8 arg0, Rect *arg1) {
    u8 on[8];
    s32 dist[6];
    V3 eye, d;
    s32 p[2], q[2];
    V3 fwd;
    s16 box[4];
    s32 i, n, min, best, a, b, t, u, v;
    u8 vis;

    if (race_has_rival_cars() && gfx_is_split_screen()) {
        car_set_detail_level(0, 1);
        car_set_detail_level(1, 1);
        return;
    }
    if (race_has_rival_cars()) {
        for (i = 0; i < D_800DE868; i++) {
            on[i] = 0;
        }
        math_get_matrix_position(&eye, &D_800DACEC[arg0]);
        for (i = 0; i < D_800DE868; i++) {
            d.x = eye.x - car_get(i)->pos.x;
            d.y = eye.y - car_get(i)->pos.y;
            d.z = eye.z - car_get(i)->pos.z;
            if (__builtin_abs(d.x) > 0x960000 || __builtin_abs(d.y) > 0x960000 || __builtin_abs(d.z) > 0x960000) {
                dist[i] = 0x7FBC0000;
            } else {
                dist[i] = math_dot_product(&d, &d);
            }
        }
        math_get_matrix_y_axis(&fwd, &D_800DAD94[arg0]->dir);
        math_divide_vector(&fwd, &fwd, math_vector_length(&fwd));
        for (i = 1; i < D_800DE868; i++) {
            gfx_project_point(p, &car_get(i)->pos);
            p[0] += arg1->w / 2;
            p[1] += arg1->h / 2;
            math_scale_vector(&d, &fwd, car_get(i)->len);
            d.x += car_get(i)->pos.x;
            d.y += car_get(i)->pos.y;
            d.z += car_get(i)->pos.z;
            gfx_project_point(q, &d);
            q[0] += arg1->w / 2;
            q[1] += arg1->h / 2;
            vis = 0;
            if (p[0] != -0x2E8 && p[1] != -0x368 && q[0] != -0x2E8 && q[1] != -0x368) {
                a = math_mul_fixed((p[0] - q[0]) * 640 / D_80049A00->w << 16, 0x28F);
                a = math_mul_fixed(a, a);
                b = math_mul_fixed((p[1] - q[1]) * 480 / D_80049A00->h << 16, 0x28F);
                n = math_mul_fixed(func_8003E284(a + math_mul_fixed(b, b)) << 2, 0x4B0000) >> 16;
                u = n * D_80049A00->w / 640; v = n * D_80049A00->h / 480; box[0] = arg1->x - u; box[1] = arg1->x + arg1->w + u; box[2] = arg1->y - v; box[3] = arg1->y + arg1->h + v;
                if (p[0] >= box[0] && p[0] <= box[1] && p[1] >= box[2] && p[1] <= box[3]) {
                    vis = 1;
                }
            }
            if (!vis) {
                dist[i] = 0x7FBC0000;
            }
        }
        for (t = 0; t < 3; t++) {
            min = 0x7FFF0000;
            best = -1;
            for (i = 0; i < D_800DE868; i++) {
                if (on[i] == 0) {
                    if (i == 0) {
                        on[0] = 2;
                        break;
                    }
                    if (dist[i] < min) {
                        min = dist[i];
                        best = i;
                    }
                }
            }
            if (best != -1) {
                if (min > 0x57E40000) {
                    break;
                }
                on[best] = 2;
            }
        }
        for (i = 0; i < D_800DE868; i++) {
            if (on[i] == 2) {
                car_set_detail_level(i, 1);
            } else {
                car_set_detail_level(i, 0);
            }
        }
    }
}
