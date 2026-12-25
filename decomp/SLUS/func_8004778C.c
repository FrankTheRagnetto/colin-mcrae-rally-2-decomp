/* math_get_vector_length - Measures the length of an arrow, even a very long one, by shrinking it first and scaling the answer back up; used for distances to the camera and to sounds. */
typedef int s32;
typedef struct { s32 x, y, z, w; } V;
s32 math_vector_length(V *);

s32 math_get_vector_length(V *v) {
    V t;

    if (v->x > 0x640000 || v->x < -0x640000 || v->y > 0x640000 || v->y < -0x640000 || v->z > 0x640000 || v->z < -0x640000) {
        t.x = v->x / 512;
        t.y = v->y / 512;
        t.z = v->z / 512;
        return math_vector_length(&t) << 9;
    }
    return math_vector_length(v);
}
