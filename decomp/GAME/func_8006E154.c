/* replay_is_recording - Tells whether a car's run is being recorded at the moment. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 *D_800DA320[];

u8 replay_is_recording(u8 arg0) {
    u8 *p;
    u8 ret;

    p = D_800DA320[arg0];
    ret = 0;
    if (p != 0) {
        ret = p[3];
    }
    return ret;
}
