/* save_store_profiles_after_race - Back in the menus after a race, saves to memory card every profile that gained something new, then the general settings if they need saving. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p0[0x14]; u32 b0 : 21; u32 off : 1; u32 b1 : 10; union { u32 c : 24; struct { u8 r, g, b, a; } s; } u; u8 p1[0x64C - 0x1C]; } E;
extern u8 D_8004E350[];
extern E D_8004E354[];
void save_clear_unlocks_changed(void);
u8 save_has_unlocks_changed(void);
void save_autosave_settings(void);
u8 save_update_profile(s32, E *);

void save_store_profiles_after_race(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (!D_8004E354[i].off && D_8004E354[i].u.c) {
            if (save_update_profile(0, &D_8004E354[i])) {
                D_8004E350[i] = 0;
            }
            D_8004E354[i].u.s.r = 0;
            D_8004E354[i].u.s.g = 0;
            D_8004E354[i].u.s.b = 0;
        }
    }
    if (save_has_unlocks_changed()) {
        save_autosave_settings();
        save_clear_unlocks_changed();
    }
}
