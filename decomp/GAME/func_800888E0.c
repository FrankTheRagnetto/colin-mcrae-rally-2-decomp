/* car_rest_on_ground - Sets a rolling car exactly on the ground: raises it if a corner is buried, otherwise lowers it until the nearest touching corner rests on the ground. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 pad[0x244]; V pt[8]; V pos; u8 p2[0x890 - 0x2B0]; s32 h[8]; u8 p3[0xACC - 0x8B0]; s8 f[8]; } Car;
extern Car *D_800DB1CC;

void car_rest_on_ground(void) {
    V d;
    s32 up = 0;
    u8 hasUp = 0;
    s32 down = -0x3E80000;
    u8 hasDown = 0;
    s32 i, t;

    d.x = 0;
    d.y = 0;
    d.z = 0;
    for (i = 7; i >= 0; i--) {
        if (D_800DB1CC->f[i] == 0) {
            t = D_800DB1CC->h[i] - D_800DB1CC->pt[i].y;
            if (t > 0 && t > up) {
                up = t;
                hasUp = 1;
            } else if (t < 0 && t > down) {
                down = t;
                hasDown = 1;
            }
        }
    }
    if (hasUp) {
        d.y = up;
    } else if (hasDown) {
        d.y = down;
    }
    D_800DB1CC->pos.y += d.y;
    D_800DB1CC->pt[0].y += d.y;
    D_800DB1CC->pt[1].y += d.y;
    D_800DB1CC->pt[2].y += d.y;
    D_800DB1CC->pt[3].y += d.y;
    D_800DB1CC->pt[4].y += d.y;
    D_800DB1CC->pt[5].y += d.y;
    D_800DB1CC->pt[6].y += d.y;
    D_800DB1CC->pt[7].y += d.y;
}
