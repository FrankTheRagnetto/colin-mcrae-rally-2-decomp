/* menu_open_challenge_setup - Prepares the challenge set-up screen: strength of the computer drivers, number of knock-out rounds that fits the players, and the special stage to race on, with only the unlocked ones offered. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x1A]; u8 unk1A, unk1B; u8 pad1C[0xC]; s32 unk28; u8 pad2C[2]; u8 unk2E, unk2F; u8 pad30[0x12]; u8 unk42, unk43; } Menu;
typedef struct { s32 unk0; u32 unk4; } Sav;
extern u8 D_8009AF60;
extern s32 D_8009AF64;
s32 race_get_player_count(void);
s32 race_get_difficulty(void);
s32 race_get_knockout_computer_level(void);
Sav *save_get_unlock_progress(void);
s32 save_is_secret_name_active(s32);
s32 race_get_knockout_rounds(void);
s32 race_get_knockout_rally(void);
void race_set_challenge_cpu_level(s32);
s32 math_count_set_bits(u32);
void race_set_knockout_rounds(s32);

void menu_open_challenge_setup(Menu *arg0) {
    switch ((u8)race_get_player_count()) {
    case 1:
    case 2:
        D_8009AF64 = 0;
        break;
    case 3:
    case 4:
        D_8009AF64 = 1;
        break;
    default:
        D_8009AF64 = 2;
        break;
    }
    if ((u8)race_get_player_count() == 1) {
        if ((u8)race_get_knockout_computer_level() == 0) {
            race_set_challenge_cpu_level((u8)(race_get_difficulty() + 1));
            arg0->unk1B = race_get_difficulty();
        } else {
            arg0->unk1B = race_get_knockout_computer_level() - 1;
        }
        arg0->unk1A = 3;
        D_8009AF60 = 1;
    } else {
        arg0->unk1B = race_get_knockout_computer_level();
        arg0->unk1A = 4;
        D_8009AF60 = 0;
    }
    if ((u8)race_get_knockout_computer_level() == 0) {
        s32 n;
        switch ((u8)race_get_player_count()) {
        case 1:
        case 2:
            n = 1;
            break;
        case 3:
        case 4:
            n = 2;
            break;
        default:
            n = 3;
            break;
        }
        race_set_knockout_rounds(n);
        arg0->unk28 &= ~0x10000;
        arg0->unk2F = race_get_knockout_rounds() - 1;
    } else {
        arg0->unk28 |= 0x10000;
    }
    arg0->unk2E = 4 - (u8)D_8009AF64;
    arg0->unk2F = race_get_knockout_rounds() - 1;
    if (arg0->unk2F >= arg0->unk2E) {
        arg0->unk2F = arg0->unk2E - 1;
    }
    switch ((u8)race_get_knockout_rally()) {
    case 1:
        arg0->unk43 = 1;
        break;
    case 3:
        arg0->unk43 = 2;
        break;
    case 5:
        arg0->unk43 = 3;
        break;
    case 7:
        arg0->unk43 = 4;
        break;
    case 8:
    default:
        arg0->unk43 = 0;
        break;
    }
    if ((u8)save_is_secret_name_active(0xD)) {
        arg0->unk42 = 5;
    } else {
        arg0->unk42 = math_count_set_bits(save_get_unlock_progress()->unk4 & 0x1F) + 1;
    }
    if (arg0->unk43 >= arg0->unk42) {
        arg0->unk43 = arg0->unk42 - 1;
    }
}
