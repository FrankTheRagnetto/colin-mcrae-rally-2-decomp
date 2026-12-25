/* math_normalize_vector - Turns an arrow of any length into one of length one with the same direction, shrinking very long ones first so the numbers do not overflow. */
typedef int s32;
typedef struct { s32 x, y, z; } V;

s32 math_vector_length(V *);
void math_divide_vector(V *, V *, s32);

void math_normalize_vector(V *dst, V *src) {
    V t;

    if (src->x > 0x640000 || src->x < -0x640000 || src->y > 0x640000 || src->y < -0x640000 || src->z > 0x640000 || src->z < -0x640000) {
        t.x = src->x / 512;
        t.y = src->y / 512;
        t.z = src->z / 512;
        math_divide_vector(dst, &t, math_vector_length(&t));
    } else {
        math_divide_vector(dst, src, math_vector_length(src));
    }
}
