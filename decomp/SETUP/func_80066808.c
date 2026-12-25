/* car_load_bent_wheels - Reads how damaged each of the four wheels was after the last stage and keeps it, from 0 to 1, for the car shown in the set-up screens. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 p0[0x23C]; s32 x23C[4]; u8 p24C[0x30]; } Rec;
typedef struct { u8 p0[0x106]; u8 x106[4]; } Src;
extern Rec D_8007A150[];
Src *car_get_carried_state(s32);
s32 math_div_fixed(s32, s32);

void car_load_bent_wheels(s32 arg0) {
    s32 i;
    Rec *r = &D_8007A150[arg0];
    Src *src = car_get_carried_state(arg0);

    for (i = 0; i < 4; i++) {
        r->x23C[i] = math_div_fixed(src->x106[i] << 16, 0xFF0000);
    }
}
