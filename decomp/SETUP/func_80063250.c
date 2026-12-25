/* car_measure_body_part - Takes one body part of the car model shown in the service area, notes its shape and works out its size and centre, for the dents. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s16 x, y, z, w, a, b; } Vtx;
typedef struct { s32 x0, x4; Vtx *v; } Geo;
typedef struct { u8 pad0[0x18]; Geo geo; } Part;
typedef struct { u8 pad0[0x10]; Part *part; u8 slot; u8 pad15[0x9F]; u8 xB4; } Arg;
typedef struct {
    Geo *geo[15]; Arg *owner[15]; s32 x78[15];
    V mid[15]; V half[15];
    s32 x1, x0, z1, z0; u8 pad22C[0x20];
    u16 n[15]; u8 count;
} Body;
void math_scale_vector(V *, V *, s32);
s32 gfx_count_model_points(Geo *);

static inline V *vp(Body *b, s32 i) { return (V *)(i * 12 + (u32)b + 0xB4); }
static inline V *vh(Body *b, s32 i) { return (V *)(i * 12 + (u32)b + 0x168); }

void car_measure_body_part(Arg *arg0, Body *arg1) {
    V v, max, min;
    s32 k, i;
    Part *p;
    s32 x1, x0, y1, y0, z1, z0;

    k = arg0->slot - 5;
    p = arg0->part;
    if (p != 0) {
        Geo *g = &p->geo;
        if (arg0->xB4 == 0) {
            arg1->owner[k] = arg0;
            arg1->geo[k] = g;
            arg1->n[k] = gfx_count_model_points(arg1->geo[k]);
            if (arg1->geo[k] != 0 && arg1->n[k] != 0) {
                x1 = y1 = z1 = -0x640000; x0 = y0 = z0 = 0x640000;
                for (i = 0; i < arg1->n[k]; i++) {
                    v.x = arg1->geo[k]->v[i].x << 11;
                    v.y = arg1->geo[k]->v[i].y << 11;
                    v.z = arg1->geo[k]->v[i].z << 11;
                    if (v.x > x1) x1 = v.x;
                    if (v.x < x0) x0 = v.x;
                    if (v.y > y1) y1 = v.y;
                    if (v.y < y0) y0 = v.y;
                    if (v.z > z1) z1 = v.z;
                    if (v.z < z0) z0 = v.z;
                    if (v.x >= 0) {
                        if (v.x > arg1->x1) arg1->x1 = v.x;
                    } else {
                        if (v.x < arg1->x0) arg1->x0 = v.x;
                    }
                    if (v.z >= 0) {
                        if (v.z > arg1->z1) arg1->z1 = v.z;
                    } else {
                        if (v.z < arg1->z0) arg1->z0 = v.z;
                    }
                }
                max.x = x1; max.y = y1; max.z = z1; min.x = x0; min.y = y0; min.z = z0;
                min.x -= max.x;
                min.y -= max.y;
                min.z -= max.z;
                math_scale_vector(&min, &min, 0x8000);
                vp(arg1, k)->x = max.x + min.x;
                vp(arg1, k)->y = max.y + min.y;
                vp(arg1, k)->z = max.z + min.z;
                vh(arg1, k)->x = max.x - vp(arg1, k)->x;
                vh(arg1, k)->y = max.y - vp(arg1, k)->y;
                vh(arg1, k)->z = max.z - vp(arg1, k)->z;
                arg1->count++;
            }
        }
    }
}
