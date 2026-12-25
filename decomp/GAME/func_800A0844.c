/* car_brake_to_stop_steerable - Brings a car to rest after the finish like the plain version, but still reads the steering, for a car being recorded or replayed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct {
    u8 pad0[0x1B2]; s8 unk1B2; s8 unk1B3; u8 pad1B4; s8 unk1B5; u8 pad1B6[2]; s8 unk1B8;
    u8 pad1B9[0x3C4 - 0x1B9]; u8 unk3C4[0xAFE - 0x3C4]; u8 unkAFE; u8 padAFF; s8 unkB00;
} Obj;
extern Obj *D_800DE430;
s32 car_read_controls();
s32 car_get_active_list();
Obj *car_get(s32);
s32 math_scale_vector();

void car_brake_to_stop_steerable(s32 arg0) {
    Obj *p;

    car_read_controls();
    p = car_get(*(s16 *)((arg0 * 2) + car_get_active_list()));
    D_800DE430 = p;
    if (p->unkAFE != 0) {
        p->unk1B3 = 0;
    } else {
        p->unk1B3 = 1;
    }
    D_800DE430->unk1B2 = 0;
    D_800DE430->unk1B5 = 1;
    D_800DE430->unkB00 = 0;
    D_800DE430->unk1B8 = 0;
    math_scale_vector(D_800DE430->unk3C4, D_800DE430->unk3C4, 0xF851);
}
