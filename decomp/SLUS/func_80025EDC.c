/* cd_load_file - Loads a whole file from the disc into new memory and waits until it is all there, then trims the memory to the exact size of the file. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800483AC[];
extern u8 D_80048414[];
extern s32 D_80054A78;

void cd_load_file(M2C_UNK *arg0) {
    s32 temp_s0;
    s32 var_v0;

    snd_stop_music();
    puts(D_80048414);
    puts(arg0);
    puts(D_800483AC);
    temp_s0 = cd_start_file_load_alloc(arg0);
loop_1:
    if (cd_poll_file_load() & 0xFF) {
        var_v0 = 0x3E7;
        do {
            var_v0 -= 1;
        } while (var_v0 >= 0);
        goto loop_1;
    }
    sys_resize_memory(temp_s0, D_80054A78);
}
