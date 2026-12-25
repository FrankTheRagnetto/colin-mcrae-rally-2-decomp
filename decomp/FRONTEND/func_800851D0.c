/* menu_update_knockout_setup - While the knock-out settings are open, applies the computer driver level; with no computer drivers it fixes the number of rounds from the number of players and locks that line. */
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x1B]; u8 unk1B; u8 pad1C[12]; s32 unk28; u8 pad2C[3]; s8 unk2F; } Obj;
extern u8 D_8009AF60;
extern s32 D_8009AF64;
void race_set_challenge_cpu_level(u8);
s32 race_get_knockout_computer_level(void);
s32 race_get_player_count(void);
void race_set_knockout_rounds();
s32 race_get_knockout_rounds(void);

void menu_update_knockout_setup(Obj *arg0) {
    if (D_8009AF60 != 0) {
        race_set_challenge_cpu_level(arg0->unk1B + 1);
    } else {
        race_set_challenge_cpu_level(arg0->unk1B);
    }
    if (!(race_get_knockout_computer_level() & 0xFF)) {
        switch (race_get_player_count() & 0xFF) {
        case 1:
        case 2:
            race_set_knockout_rounds(1);
            break;
        case 3:
        case 4:
            race_set_knockout_rounds(2);
            break;
        default:
            race_set_knockout_rounds(3);
            break;
        }
        arg0->unk28 &= ~0x10000;
        arg0->unk2F = race_get_knockout_rounds() - D_8009AF64 - 1;
    } else {
        arg0->unk28 |= 0x10000;
    }
}
