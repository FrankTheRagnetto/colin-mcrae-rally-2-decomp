/* trk_get_ground_height - Finds the ground under a point: how high it is, which way it slopes and what surface it is made of. */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
extern u16 D_800D7048;
u8 trk_find_ground_triangle(Vec *, s16 *, s32);
u8 trk_is_point_in_triangle(Vec *, s16, s32);
s32 trk_get_height_on_triangle(Vec *, s16, s32, s32, s32);

s32 trk_get_ground_height(Vec *arg0, s32 arg1, s16 *arg2, s32 arg3, s32 arg4) {
    Vec pos;
    Vec *p = &pos;

    pos = *arg0;
    p->x += 0x400000;
    p->z += 0x400000;
    if (*arg2 < 0 || *arg2 >= D_800D7048) {
        *arg2 = -1;
    }
if (*arg2 == -1) { if (!trk_find_ground_triangle(p, arg2, arg4)) return arg4; return trk_get_height_on_triangle(p, *arg2, arg4, arg1, arg3); }
 if (!trk_is_point_in_triangle(p, *arg2, 0)) { if (!trk_find_ground_triangle(p, arg2, arg4)) { *arg2 = -1; return arg4; } } return trk_get_height_on_triangle(p, *arg2, arg4, arg1, arg3); }