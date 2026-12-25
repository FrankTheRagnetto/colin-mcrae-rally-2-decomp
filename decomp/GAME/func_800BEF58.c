/* trk_set_knocked_draw_order - Changes the drawing order of the knocked-down objects when the player looks from inside the car. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 pad0[0x4A]; s16 unk4A; } Obj;
extern Obj **D_800D7330;
extern u8 D_800E19D8;
s32 cam_get_view_kind(u8);

void trk_set_knocked_draw_order(u8 arg0) {
    s32 v;
    s32 i;

    if (cam_get_view_kind(arg0) == 3) {
        v = 0x40;
    } else {
        v = 1;
    }
    for (i = 0; i < D_800E19D8; i++) {
        if (D_800D7330[i] != NULL) {
            D_800D7330[i]->unk4A = v;
        }
    }
}
