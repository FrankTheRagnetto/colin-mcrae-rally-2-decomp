/* pad_start_vibration - Starts a vibration with a given strength and fading speed, but only if it is stronger than the one already running. It can add one short kick of the small motor. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct {
    u8 pad[0x68];
    u32 b0 : 8;
    u32 level : 8;
    u32 kind : 8;
    u32 b24 : 1;
    u32 b25 : 1;
    u32 b26 : 1;
    u32 b27 : 1;
    u32 b28 : 1;
} Entry;
Entry *pad_get_state(s32);

static inline s32 active(s32 arg0) {
    return pad_get_state(arg0)->b28;
}

void pad_start_vibration(s32 arg0, u8 arg1, u8 arg2, u8 arg3) {
    Entry *p;
    u32 v;

    p = pad_get_state(arg0);
    if (active(arg0)) {
        v = arg1;
        if (p->level < v) {
            p->level = arg1;
            p->kind = arg2;
            p->b25 = 1;
            p->b26 = arg3;
        }
    }
}
