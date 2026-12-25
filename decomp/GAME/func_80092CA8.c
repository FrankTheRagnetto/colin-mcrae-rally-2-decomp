/* car_apply_handbrake_cheats - Turns the handbrake into a special button for two bonus cheats: one pushes the car forward like a turbo, the other launches something ahead of the car. The real handbrake is then switched off. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct {
    u8 pad0[0x1B5];
    u8 unk1B5;
    u8 pad1B6[0x31C - 0x1B6];
    u8 unk31C[0x580 - 0x31C];
    Vec pos;
    u8 pad58C[0x72C - 0x58C];
    s32 unk72C;
    u8 pad730[0xA2C - 0x730];
    s32 unkA2C;
    u8 padA30[0xABA - 0xA30];
    s8 id;
    u8 padABB[0xB00 - 0xABB];
    u8 unkB00;
} Car;
typedef struct { u8 kind; u8 pad1[7]; } Ent;
typedef struct { s32 unk0; Ent *ent; } Tab;
typedef struct { u8 pad0[0x38]; u8 kind; } Info;
extern Car *D_800DB580;
u8 race_is_cheat_on(s32);
u8 race_get_view_count(void);
u8 replay_is_playing(u8);
Info *replay_get_recording(s32);
Tab *race_get_state_table(void);
u8 race_is_championship_finale(void);
u8 race_is_arcade(void);
u8 race_is_head_to_head_stage(void);
void car_fire_cheat_shot(u8);

void car_apply_handbrake_cheats(void) {
    Vec v;
    u8 on = 0;

    if (race_is_cheat_on(5)) {
        D_800DB580->unkA2C = 0;
        if (D_800DB580->id < race_get_view_count() && replay_is_playing(D_800DB580->id)) {
            on = replay_get_recording(D_800DB580->id)->kind == 6;
        }
        if (race_get_state_table()->ent[D_800DB580->id].kind == 6) {
            on = 1;
        }
        if (on) {
            if (D_800DB580->unk1B5 != 0) {
                if (D_800DB580->unk72C <= 0x2C000) {
                    D_800DB580->unkA2C = 0x10000;
                } else if (D_800DB580->unk72C <= 0x30000) {
                    D_800DB580->unkA2C = D_800DB580->unk72C - 0x2C000;
                    D_800DB580->unkA2C = math_mul_fixed(D_800DB580->unkA2C, 0x40000);
                    if (D_800DB580->unkA2C > 0x10000) {
                        D_800DB580->unkA2C = 0x10000;
                    }
                    D_800DB580->unkA2C = 0x10000 - D_800DB580->unkA2C;
                }
                math_scale_vector(&v, D_800DB580->unk31C, math_mul_fixed(D_800DB580->unkA2C, 0x4000));
                D_800DB580->pos.x += v.x;
                D_800DB580->pos.y += v.y;
                D_800DB580->pos.z += v.z;
            }
            D_800DB580->unk1B5 = 0;
        }
    } else if (race_is_cheat_on(0)) {
        if (race_is_championship_finale() || race_is_arcade() || race_is_head_to_head_stage()) {
            if (D_800DB580->unkB00 != 0 && D_800DB580->unk1B5 != 0) {
                car_fire_cheat_shot(D_800DB580->id);
            }
        }
        D_800DB580->unk1B5 = 0;
    }
}
