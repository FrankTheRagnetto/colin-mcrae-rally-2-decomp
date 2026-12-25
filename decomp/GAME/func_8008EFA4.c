/* snd_play_codriver_queue - Speaks the co-driver's waiting words one after the other: starts the first, waits until it ends, then moves the list up. Each word is started twice at once. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 id, h, f; } E;
extern s32 D_800DB220;
extern E D_800DB2C0[];
u8 snd_is_playing(s32);
s32 snd_play_effect(s32, s32);
u8 car_is_codriver_silenced(s32);
s32 car_is_codriver_silenced_copy(s32);

void snd_play_codriver_queue(void) {
    s32 i, h;

    if ((D_800DB2C0[0].f & 2) && !car_is_codriver_silenced(0)) {
        car_is_codriver_silenced_copy(0);
        if (D_800DB2C0[0].f & 1) {
            if (!snd_is_playing(D_800DB2C0[0].h)) {
                for (i = 1; i < 20; i++) {
                    D_800DB2C0[i - 1] = D_800DB2C0[i];
                }
                D_800DB2C0[19].h = -1;
                D_800DB2C0[19].id = -1;
                D_800DB2C0[19].f &= ~2;
                D_800DB2C0[19].f &= ~1;
            }
        } else {
            h = snd_play_effect(D_800DB2C0[0].id, D_800DB220);
            snd_play_effect(D_800DB2C0[0].id, D_800DB220);
            D_800DB2C0[0].h = h;
            D_800DB2C0[0].f |= 1;
        }
    }
}
