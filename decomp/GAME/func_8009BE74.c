/* car_build_collision_box - Builds the upright collision box around a car, however it is tilted or rolled, once per tick. */
typedef unsigned char u8; typedef int s32;
#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { s32 x, y, z; } V;
typedef struct { V a, b, c; } M;
typedef struct {
    s32 l, w, hi, lo;
    V dir, side;
    u8 done; u8 pad29[0x63];
    V *pts; V *org;
} Box;
s32 math_dot_product(V *, V *);
void car_place_collision_box_corners(Box *, V *);

static inline void setDir(Box *b, V *v) {
    b->dir = *v;
    b->dir.y = 0;
    math_divide_vector(&b->dir, &b->dir, math_vector_length(&b->dir));
    b->side.x = b->dir.z;
    b->side.y = 0;
    b->side.z = -b->dir.x;
}

void car_build_collision_box(Box *arg0, M *arg1, V *arg2, V *arg3) {
    V d;
    s32 i, a, b;

    if (arg0->done == 0) {
        arg0->l = arg0->w = arg0->hi = arg0->lo = 0;
        if (ABS(arg1->a.y) > 0xFD70) {
            setDir(arg0, &arg1->b);
        } else {
            setDir(arg0, &arg1->a);
        }
        for (i = 0; i < 8; i++) {
            d.x = arg3[i].x - arg2->x;
            d.y = arg3[i].y - arg2->y;
            d.z = arg3[i].z - arg2->z;
            a = math_dot_product(&d, &arg0->dir);
            b = math_dot_product(&d, &arg0->side);
            if (a > 0 && a > arg0->l) arg0->l = a;
            if (b > 0 && b > arg0->w) arg0->w = b;
            if (d.y > arg0->hi) arg0->hi = d.y;
            if (d.y < arg0->lo) arg0->lo = d.y;
        }
        arg0->hi += arg2->y;
        arg0->lo += arg2->y;
        arg0->org = arg2;
        arg0->pts = arg3;
        arg0->done = 1;
        car_place_collision_box_corners(arg0, arg2);
    }
}
