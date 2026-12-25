/* car_show_broken_glass - Makes the windows and lamps of the shown car look cracked or broken, according to the damage left from the last stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_80075D40[];
extern s32 D_80075D60[];
u8 *car_get_carried_state(s32);
s32 math_div_fixed(s32, s32);
void car_set_service_glass_state(s32, s32, u8);

void car_show_broken_glass(s32 arg0) {
    u8 *p;
    s32 v;
    u8 i;

    p = car_get_carried_state(arg0);
    for (i = 0; i < 8; i++) {
        v = math_div_fixed(((u8 *)(i + (s32)p))[0x120] << 16, 0xFF0000);
        if (v > D_80075D40[i]) {
            car_set_service_glass_state(arg0, 2, i);
        } else if (v > D_80075D60[i]) {
            car_set_service_glass_state(arg0, 1, i);
        }
    }
}
