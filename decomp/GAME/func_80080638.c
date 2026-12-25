/* car_get_data_section - Finds one numbered section inside a car's data block, such as its on-car camera spots. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0xABA]; s8 id; } Obj;
extern u16 *D_800DAF18[];
u8 *car_get_data_section(Obj *arg0, s32 arg1) {
    s32 i;
    u16 *q;
    u16 *p = D_800DAF18[arg0->id];
    for (i = 0; i < arg1; i++) {
        p++;
    }
    q = p;
    p = D_800DAF18[arg0->id];
    return (u8 *)p + *q;
}
