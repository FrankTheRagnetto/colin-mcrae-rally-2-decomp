/* cam_snap_cockpit_view - Turns the inside camera straight to the car's direction, with its small fixed tilt, then places it at the driver's head. */
typedef int s32; typedef short s16;
typedef struct { s32 m[9]; s32 t[3]; } Mat;
typedef struct { s32 a, b; Mat mat; } Obj;
extern s16 D_800D6E2C;
void math_pitch_transform(Mat *, s32);
void cam_place_in_cockpit(Obj *, Mat *);

void cam_snap_cockpit_view(Obj *arg0, Mat *arg1) {
    arg0->mat = *arg1;
    arg0->mat.m[0] = -arg1->m[2];
    arg0->mat.m[3] = -arg1->m[5];
    arg0->mat.m[6] = -arg1->m[8];
    arg0->mat.m[2] = arg1->m[0];
    arg0->mat.m[5] = arg1->m[3];
    arg0->mat.m[8] = arg1->m[6];
    math_pitch_transform(&arg0->mat, D_800D6E2C);
    cam_place_in_cockpit(arg0, arg1);
}
