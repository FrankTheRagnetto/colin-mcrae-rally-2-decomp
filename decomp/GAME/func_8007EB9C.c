/* cam_find_nearest_trackside - Finds which trackside camera of the stage is nearest to the car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z, pad; } V;
typedef struct { u8 p[0x34]; V pos; u8 q[0x28]; } E;
extern u32 D_800D6E84;
extern E *D_800DAEC4;
s32 math_get_vector_length(V *);

u32 cam_find_nearest_trackside(V *arg0) {
    V d;
    s32 best = 0x270F0000;
    u32 i;
    u32 r = 0;

    for (i = 0; i < D_800D6E84; i++) {
        V *p = &((E *)(i * sizeof(E) + (u32)D_800DAEC4))->pos;
        s32 n;
        d.x = p->x - arg0->x;
        d.y = p->y - arg0->y;
        d.z = p->z - arg0->z;
        n = math_get_vector_length(&d);
        if (n < best) {
            r = i;
            best = n;
        }
    }
    return r;
}
