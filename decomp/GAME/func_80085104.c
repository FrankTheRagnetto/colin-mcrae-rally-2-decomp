/* car_count_wheels_on_ground - Checks which of the four wheels touch the ground, counts them, and splits the car's weight between those that do. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct {
    u8 p0[0x248]; V unk248[4]; u8 p1[0x498]; s32 unk710; u8 p2[0x154]; s32 unk868; u8 p3[0x24]; s32 unk890[4];
    u8 p4[0x228]; u8 unkAC8; u8 p5[0x3B]; u8 unkB04[4];
} C;
extern C *D_800DB1CC;
#define c D_800DB1CC

void car_count_wheels_on_ground(void) {
    s32 i, a, b;

    c->unkAC8 = 0;
    for (i = 0; i < 4; i++) {
        a = c->unk890[i];
        b = c->unk248[i].x;
        if (a - b >= 0 ? a - b <= 0xCCCB : b - a <= 0xCCCB) {
            c->unkB04[i] = 1;
            c->unkAC8++;
        } else {
            c->unkB04[i] = 0;
        }
    }
    if (c->unkAC8 == 0) {
        c->unk868 = 0;
    } else if (c->unkAC8 == 4) {
        c->unk868 = c->unk710 / 4;
    } else if (c->unkAC8 == 2) {
        c->unk868 = c->unk710 / 2;
    } else if (c->unkAC8 == 1) {
        c->unk868 = c->unk710;
    } else {
        c->unk868 = c->unk710 / c->unkAC8;
    }
}
