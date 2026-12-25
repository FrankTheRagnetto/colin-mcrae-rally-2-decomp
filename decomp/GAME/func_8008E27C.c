/* trk_get_ground_for_camera - Looks up the ground height under a point for the camera, a shorter version of the usual ground question. */
typedef int s32;
void trk_get_ground_at_point();

void trk_get_ground_for_camera(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 sp18;

    trk_get_ground_at_point(arg0, arg1, arg2, arg3, &sp18, arg4);
}
