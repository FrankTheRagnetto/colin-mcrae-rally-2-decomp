/* car_reset_loose_panels - Puts a car's four hinged body panels back in their fixed place, so none is hanging loose any more. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { s32 m[12]; } Blk;
typedef struct { u8 a[0x18]; Blk src; Blk dst; } Obj;
typedef struct { Obj *o; u8 b[0x98]; } Rec;
typedef struct { u8 a[0xABA]; s8 idx; } Car;
extern Rec *D_800D6CAC[4];
extern s32 D_800DA404;
extern Car *D_800DA540;
void srand(s32);
void car_restore_parts_stub(s32);
s32 car_get_extra_part_count(void);
void car_stub_clear_effects(s32);

void car_reset_loose_panels(Car *arg0) {
    s32 i;
    s32 idx;

    srand(0x190);
    car_stub_clear_effects(car_get_extra_part_count() - D_800DA404);
    D_800DA404 = 0;
    D_800DA540 = arg0;
    car_restore_parts_stub(arg0->idx);
    idx = D_800DA540->idx;
    for (i = 3; i >= 0; i--) {
        Obj *o = D_800D6CAC[i][idx].o;
        if (o) {
            o->dst = o->src;
            D_800D6CAC[i][idx].o = 0;
        }
    }
}
