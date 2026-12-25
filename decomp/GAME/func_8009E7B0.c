/* car_clamp_hit_point - Keeps the point where a car was hit within the car's own size, on each side, so a collision never pushes from outside the bodywork. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V;

#define CLAMP(f) { \
    s32 b = arg1->f, a = arg0->f; \
    if (a >= 0 ? b < a : b < -a) { \
        if (arg0->f < 0) arg0->f = -arg1->f; else arg0->f = arg1->f; \
    } \
}

void car_clamp_hit_point(V *arg0, V *arg1, u8 arg2) {
    CLAMP(x)
    if (arg2) {
        CLAMP(y)
    }
    CLAMP(z)
}
