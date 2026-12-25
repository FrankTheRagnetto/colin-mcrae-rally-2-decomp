/* trk_update_route_weather - For each car, works out a condition that changes gradually along the stage, probably how wet the road is at that point. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 pad0[0xABA]; s8 unkABA; } Car;
typedef struct { u32 unk0; u32 unk4; s32 unk8; } Snd;
typedef struct { u8 pad0[0x14]; s32 unk14; s32 unk18; s32 unk1C; u32 unk20; u32 unk24; } Par;
extern Car *D_800DE5D0[];
extern Par D_800E3CD0;
extern Snd *D_800E3D30;
u8 trk_is_loop_stage(void);
s16 car_get_count(void);
s16 *car_get_active_list(void);
u32 trk_get_car_route_point(Car *);
s32 math_mul_fixed(s32, s32);

void trk_update_route_weather(void) {
    s16 *list;
    Car *c;
    Snd *p;
    s32 i;

    if (trk_is_loop_stage() == 0) {
        i = car_get_count();
        list = car_get_active_list();
        for (i--; i >= 0; i--) {
            c = D_800DE5D0[list[i]];
            p = &D_800E3D30[c->unkABA];
            p->unk0 = trk_get_car_route_point(c);
            if (p->unk0 != p->unk4) {
                p->unk4 = p->unk0;
                if (p->unk0 <= D_800E3CD0.unk20) {
                    p->unk8 = D_800E3CD0.unk14;
                } else if (p->unk0 >= D_800E3CD0.unk24) {
                    p->unk8 = D_800E3CD0.unk18;
                } else {
                    p->unk8 = (p->unk0 - D_800E3CD0.unk20) << 16;
                    p->unk8 = math_mul_fixed(p->unk8, D_800E3CD0.unk1C);
                    p->unk8 += D_800E3CD0.unk14;
                }
            }
        }
    }
}
