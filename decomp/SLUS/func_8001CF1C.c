/* ai_get_computer_driver - Tells which computer driver fills a starting place, or minus one if a human has it. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 13; u32 locked : 1; u32 slot : 4; u32 hi : 14; u8 pad4[0x2C]; } Entry;
typedef struct { u8 name[0xC4]; } Name;
extern u8 D_800482C8[];
extern Name D_8004DA28[];
extern Entry D_8004E050[];
s32 race_get_game_mode(void);
s32 strcmp(void *, void *);

s32 ai_get_computer_driver(u8 arg0) {
    if ((u8)race_get_game_mode() == 4) {
        if (strcmp(&D_8004DA28[arg0], D_800482C8) == 0 || arg0 >= 8) {
            return D_8004E050[arg0].slot;
        }
    } else {
        if (!D_8004E050[arg0].locked) {
            return D_8004E050[arg0].slot;
        }
    }
    return -1;
}
