/* car_lift_out_of_ground - Raises the whole car just enough that its deepest corner is no longer below the ground. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { u8 p0[0x244]; V v[9]; u8 p1[0x890 - 0x2B0]; s32 h[8]; u8 p2[0xACC - 0x8B0]; s8 off[8]; } G;
extern G *D_800DB1CC;

void car_lift_out_of_ground(void) {
    V v;
    s32 i, d;
    s32 max = 0;
    u8 hit = 0;

    v.x = 0;
    v.y = 0;
    v.z = 0;
    for (i = 7; i >= 0; i--) {
        if (D_800DB1CC->off[i] == 0) {
            d = D_800DB1CC->h[i] - D_800DB1CC->v[i].y;
            if (d > 0 && max < d) {
                max = d;
                hit = 1;
            }
        }
    }
    if (hit) {
        v.y = max;
    }
    D_800DB1CC->v[8].y += v.y;
    D_800DB1CC->v[0].y += v.y;
    D_800DB1CC->v[1].y += v.y;
    D_800DB1CC->v[2].y += v.y;
    D_800DB1CC->v[3].y += v.y;
    D_800DB1CC->v[4].y += v.y;
    D_800DB1CC->v[5].y += v.y;
    D_800DB1CC->v[6].y += v.y;
    D_800DB1CC->v[7].y += v.y;
}
