/* cam_prepare_on_car_view - When an on-car view is chosen, notes whether the view being left was also on the car, so the car is lifted together with the camera or not. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_800DA690[];

void cam_prepare_on_car_view(u8 *arg0, s32 *arg1) {
    s32 *p;
    s32 t;
    s32 v;

    p = D_800DA690;
    p += *arg0;
    t = arg1[1];
    if (t == 1 || t == 2 || t == 10) {
        v = 0x10000;
    } else {
        v = 0;
    }
    *p = v;
}
