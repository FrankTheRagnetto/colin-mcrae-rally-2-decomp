/* car_get_model_name - Gives the full name of a car, such as Ford Focus or Mini Cooper S, in the chosen language. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
s32 sys_get_program(void);
s32 text_get_string(s32);

s32 car_get_model_name(s32 arg0) {
    if (sys_get_program() == 1) {
        return text_get_string(arg0 + 0x98);
    }
    if (sys_get_program() == 4) {
        return text_get_string(arg0 + 0xC2);
    }
    return 0;
}
