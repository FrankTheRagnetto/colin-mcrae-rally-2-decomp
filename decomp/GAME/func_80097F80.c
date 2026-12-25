/* car_break_small_parts - Changes the look of eight small parts (probably windows and lamps) to cracked and then broken when their wear passes two limits, with a smashing sound. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 p0[0x240]; s32 v[0x88]; u8 id[11]; u8 near[8]; u8 far[8]; u8 p1[9]; } T;
typedef struct { u8 p0[0xABA]; s8 who; } C;
typedef struct { u8 p0[0xC]; u8 kind; } K;
extern T *D_800D6F60;
extern s32 D_800D6F88[];
extern s32 D_800D6FA8[];
u8 race_get_view_count(void);
K *car_get_model_info(s32);
void car_stub_part_fully_damaged(T *, C *, u8);
void car_set_glass_state(C *, s32, s32);
void snd_play_part_breaking(s32, s32, s32);

void car_break_small_parts(C *arg0, u8 arg1) {
    T *t = &D_800D6F60[arg0->who];
    u8 i, id;

    if (car_get_model_info(arg0->who)->kind == 0x43) {
        for (i = 0; i < 8; i++) {
            id = t->id[i];
            if (t->far[i] == 0 || t->near[i] == 0) {
                if (t->v[i + 0x1A] > D_800D6F88[i] && t->far[i] == 0) {
                    car_set_glass_state(arg0, 2, i);
                    t->far[i] = 1;
                    if (!arg1) {
                        car_stub_part_fully_damaged(t, arg0, id);
                        if (arg0->who < race_get_view_count()) {
                            switch (i) {
                            case 0: case 1: case 2: case 3:
                                snd_play_part_breaking(arg0->who, 2, arg0->who);
                                break;
                            case 4: case 5: case 6: case 7:
                                snd_play_part_breaking(arg0->who, 0, arg0->who);
                                break;
                            }
                        }
                    }
                } else if (t->v[i + 0x1A] > D_800D6FA8[i] && t->near[i] == 0) {
                    car_set_glass_state(arg0, 1, i);
                    t->near[i] = 1;
                    if (!arg1) {
                        if (arg0->who < race_get_view_count()) {
                            switch (i) {
                            case 0: case 1: case 2: case 3:
                                snd_play_part_breaking(arg0->who, 2, arg0->who);
                                break;
                            case 4: case 5: case 6: case 7:
                                snd_play_part_breaking(arg0->who, 0, arg0->who);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}
