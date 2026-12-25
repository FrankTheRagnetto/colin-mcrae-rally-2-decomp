/* trk_get_ground_at_point - Looks up the ground under a point of the track: gives its height and slope, which piece of ground it is, and what it is made of. (a best reading, not sure) */
typedef int s32; typedef short s16;
s32 trk_get_ground_height(s32, s32, s32, s16 *, s32);
s32 trk_get_ground_surface(s32);

s32 trk_get_ground_at_point(s32 arg0, s32 arg1, s32 arg2, s16 *arg3, s16 *arg4, s32 arg5) {
    s32 r = trk_get_ground_height(arg0, arg1, arg2, arg4, arg5);

    *arg3 = trk_get_ground_surface(*arg4);
    return r;
}
