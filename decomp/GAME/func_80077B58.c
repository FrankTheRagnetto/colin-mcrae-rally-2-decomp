/* cam_leave_on_car_view - When a player leaves an on-car view, makes the car visible again, unless the next view is the bonnet one, which shows only part of it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s32 unk4; } Ev;
extern s32 D_800DA690[];
void cam_finish_bonnet_view(Ev *, Ev *);
void gfx_set_car_visibility(u8, u8, s32, s32);

void cam_leave_on_car_view(Ev *arg0, Ev *arg1) {
    s32 *p;
    s32 t;
    s32 v;

    if (arg0->unk4 == 1 && arg1->unk4 == 2) {
        cam_finish_bonnet_view(arg1, arg0);
    } else {
        gfx_set_car_visibility(arg0->unk2, arg0->unk1, 1, 1);
    }
    p = D_800DA690;
    p += arg0->unk0;
    t = arg1->unk4;
    if (t == 1 || t == 2 || t == 10) {
        v = 0x10000;
    } else {
        v = 0;
    }
    *p = v;
}
