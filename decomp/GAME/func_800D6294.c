/* gfx_update_sun_direction - Works out which way the sun lies from its place in the sky, and passes it on so shadows fall the opposite way. (a best reading, not sure) */
typedef int s32;
typedef struct { s32 x, y, z; } Vec;
extern Vec D_800E420C;
void gfx_get_sun_direction(Vec *);
void gfx_get_sky_heights(s32 *, s32 *, s32 *);
void gfx_store_light_ground_direction(Vec *);
void math_divide_vector(Vec *, Vec *, s32);
s32 math_mul_fixed(s32, s32);
s32 func_8003E284(s32);
#define ABS(x) ((x) < 0 ? -(x) : (x))

void gfx_update_sun_direction(void) {
    Vec a;
    Vec o;
    Vec b;
    s32 m, n;

    gfx_get_sun_direction(&a);
    gfx_get_sky_heights(&o.x, &o.y, &o.z);
    b = a;
    b.y += o.x;
    if (ABS(b.x) > ABS(b.y) && ABS(b.x) > ABS(b.z)) {
        m = b.x;
    } else if (ABS(b.y) > ABS(b.x) && ABS(b.y) > ABS(b.z)) {
        m = b.y;
    } else {
        m = b.z;
    }
    if (m < 0) m = -m;
    math_divide_vector(&b, &b, m);
    n = math_mul_fixed(b.x, b.x) + math_mul_fixed(b.y, b.y) + math_mul_fixed(b.z, b.z);
    math_divide_vector(&D_800E420C, &b, func_8003E284(n) * 4);
    gfx_store_light_ground_direction(&D_800E420C);
}
