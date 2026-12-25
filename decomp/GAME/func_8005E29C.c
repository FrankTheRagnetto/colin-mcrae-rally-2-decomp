/* car_alloc_lamp_records - Reserves one lamp record for each car in the race. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern s32 D_800D6B10;
extern void *D_800D8F2C[];
extern void car_free_lamp_records(void);
void *sys_alloc_memory(s32);

void car_alloc_lamp_records(s32 arg0) {
    s32 i;

    D_800D6B10 = arg0;
    sys_register_cleanup(car_free_lamp_records, 0);
    for (i = 0; i < arg0; i++) D_800D8F2C[i] = sys_alloc_memory(0x9C);
}
