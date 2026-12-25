/* menu_start_knockout - Confirms the knock-out settings: level of the computer drivers, number of rounds and which rally's special stage to use, then draws the pairs of drivers at random. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x1B]; u8 unk1B; u8 pad1C[0x13]; u8 unk2F; u8 pad30[0x13]; u8 unk43; } Menu;
extern u8 D_8009AF60;
extern u8 D_8009AF64;
void race_set_challenge_cpu_level(u8);
void race_set_knockout_rounds(u8);
void race_set_knockout_rally(s32);

void menu_start_knockout(Menu *arg0) {
    if (D_8009AF60 != 0) {
        race_set_challenge_cpu_level(arg0->unk1B + 1);
    } else {
        race_set_challenge_cpu_level(arg0->unk1B);
    }
    race_set_knockout_rounds(arg0->unk2F + D_8009AF64 + 1);
    race_set_knockout_unused_number(1);
    switch (arg0->unk43) {
    case 1:
        race_set_knockout_rally(1);
        break;
    case 2:
        race_set_knockout_rally(3);
        break;
    case 3:
        race_set_knockout_rally(5);
        break;
    case 4:
        race_set_knockout_rally(7);
        break;
    case 0:
    default:
        race_set_knockout_rally(8);
        break;
    }
    race_draw_knockout_bracket();
    trk_select_knockout_stage();
    menu_request_page(menu_get_start_race_page());
}
