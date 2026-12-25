/* cam_get_car_position - Gives the position of a car, so the nearest trackside camera can be found. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x6F0]; void *unk6F0; } Obj;
extern Obj *D_800DE5D0[];
void math_get_matrix_position(void *, void *);
void *cam_get_car_position(void *arg0, u8 arg1) {
    math_get_matrix_position(arg0, D_800DE5D0[arg1]->unk6F0);
    return arg0;
}
