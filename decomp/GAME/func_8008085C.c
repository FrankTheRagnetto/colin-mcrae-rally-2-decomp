/* car_balance_head_to_head_power - In two-player head-to-head arcade races, with the help switched on, gives the car behind a little more engine pull and the car in front a little less; the further apart they are, the stronger the help. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p0[0x73C]; s32 u73C, u740; u8 p1[0xABA - 0x744]; s8 id; u8 p2[0xB20 - 0xABB]; } C;
u8 race_is_catch_up_help_on(void);
u8 race_get_view_count(void);
u8 race_is_arcade(void);
s32 race_get_net_progress(s32);
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);

void car_balance_head_to_head_power(C *arg0, s16 *arg1, s16 arg2) {
    C *a, *b;
    s32 d, v, r;

    if (race_get_view_count() == 2 && arg2 == 2 && race_is_arcade() && race_is_catch_up_help_on()) {
        a = &arg0[arg1[0]];
        b = &arg0[arg1[1]];
        d = race_get_net_progress(a->id) - race_get_net_progress(b->id);
        v = d << 16;
        if (v < 0) v = -v;
if (v <= 0x30000) r = 0; else if (v >= 0xF0000) r = 0x10000; else { r = v - 0x30000; r = math_mul_fixed(r, math_reciprocal_fixed(0xC0000)); if (r < 0) r = 0; else if (r > 0x10000) r = 0x10000; }
        r = math_mul_fixed(r, 0xCCC);
        if (d < 0) {
            b->u73C = b->u740 - r;
            a->u73C = a->u740 + r;
        } else {
            a->u73C = a->u740 - r;
            b->u73C = b->u740 + r;
        }
    }
}
