/* menu_update_duel_rules - On the two-driver race rules page, shows the number from 1 to 10 that belongs to the chosen way of winning (laps, seconds of gap, or laps led) and stores every change. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern u8 D_8009B418[];
extern s32 D_800A1B04;
typedef struct { u8 p[0x1B]; u8 mode; u8 q[0x10]; s16 u2C; s8 u2E; u8 u2F; } O;
s32 race_get_saved_laps(void);
s32 race_get_saved_duel_time_gap(void);
s32 race_get_saved_duel_laps_led(void);
void race_set_saved_laps(s32);
void race_save_duel_time_gap(s32);
void race_save_duel_laps_led(s32);
void race_set_lap_count(u8);
void race_set_duel_time_gap(s32);
void race_set_duel_laps_to_lead(s32);
void menu_slide_title(u8 *);

void menu_update_duel_rules(O *arg0) {
    if (D_800A1B04 != arg0->mode) {
        switch (arg0->mode) {
        case 0:
            arg0->u2F = race_get_saved_laps() - 1;
            arg0->u2E = 0xA;
            arg0->u2C = 4;
            break;
        case 1:
            arg0->u2F = race_get_saved_duel_time_gap() - 1;
            arg0->u2E = 0xA;
            arg0->u2C = 6;
            break;
        case 2:
            arg0->u2F = race_get_saved_duel_laps_led() - 1;
            arg0->u2E = 0xA;
            arg0->u2C = 5;
            break;
        }
        D_800A1B04 = arg0->mode;
    }
    switch (arg0->mode) {
    case 0:
        race_set_lap_count(arg0->u2F + 1);
        race_set_saved_laps(arg0->u2F + 1);
        break;
    case 1:
        race_set_duel_time_gap(arg0->u2F + 1);
        race_save_duel_time_gap(arg0->u2F + 1);
        break;
    case 2:
        race_set_duel_laps_to_lead(arg0->u2F + 1);
        race_save_duel_laps_led(arg0->u2F + 1);
        break;
    }
    menu_slide_title(D_8009B418);
}
