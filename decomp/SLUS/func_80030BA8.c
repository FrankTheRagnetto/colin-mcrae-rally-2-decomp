/* pad_set_axis_calibration - Stores the centre and the two end positions of one stick or pedal of a controller, so its full travel counts as full. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 pad[14]; s32 a[4]; s32 b[4]; s32 c[5]; } S;
extern S D_80057EC4[];
s32 math_reciprocal_fixed(s32);
void pad_set_axis_calibration(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    D_80057EC4[arg0].a[arg1] = arg2;
    D_80057EC4[arg0].b[arg1] = math_reciprocal_fixed(arg3 - arg2);
    D_80057EC4[arg0].c[arg1] = math_reciprocal_fixed(arg4 - arg2);
}
