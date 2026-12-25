/* car_apply_knock_to_shown_body - Chooses how deep and how wide one remembered knock must dent the car shown in the set-up screens, then dents it the flat way or the round way according to its kind. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 p[0x26A]; u8 on; u8 q[0x27A - 0x26B]; u8 vis; u8 r; } Car;
typedef struct { u8 p[0x138]; } Shad;
typedef struct { u8 p[0x24]; s32 max; s32 t; u8 mode; u8 q[3]; s32 x30, x34, x38; } Light;
extern Shad D_80079244[];
extern Light D_8007A0E4;
extern Car D_8007A150[];
s32 math_mul_fixed(s32, s32);
void car_dent_shown_body_flat(Car *, Shad *);
void car_dent_shown_body_round(Car *);


void car_apply_knock_to_shown_body(s32 arg0) {
    s32 v, m;

    if (D_8007A150[arg0].on != 0 && D_8007A150[arg0].vis != 0) {
        switch (D_8007A0E4.mode) {
        case 0:
            D_8007A0E4.x30 = math_mul_fixed(D_8007A0E4.t, 0x5999);
            D_8007A0E4.x34 = math_mul_fixed(D_8007A0E4.t, 0x9999);
            D_8007A0E4.x38 = math_mul_fixed(D_8007A0E4.t, 0xB333);
            car_dent_shown_body_flat(&D_8007A150[arg0], &D_80079244[arg0]);
            break;
        case 1:
            v = math_mul_fixed(D_8007A0E4.t, 0x8000);
            m = 0x4000;
            if (v > m) {
                v = m;
            }
            D_8007A0E4.x30 = v;
            D_8007A0E4.x34 = v;
            D_8007A0E4.x38 = v;
            car_dent_shown_body_round(&D_8007A150[arg0]);
            break;
        default:
            D_8007A0E4.max = 0x4000;
            v = math_mul_fixed(D_8007A0E4.t, 0x8000);
            if (v > D_8007A0E4.max) {
                v = D_8007A0E4.max;
            }
            D_8007A0E4.x30 = v;
            D_8007A0E4.x34 = v;
            D_8007A0E4.x38 = v;
            car_dent_shown_body_round(&D_8007A150[arg0]);
            break;
        }
    }
}
