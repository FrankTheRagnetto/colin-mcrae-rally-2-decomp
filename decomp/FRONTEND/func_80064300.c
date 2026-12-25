/* save_update_player_profile - Saves one player's profile to the memory card and, if it worked, marks it as saved. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad[0x2C]; } Entry;
typedef struct { u8 b[0x64C]; } Slot;
extern Entry D_8004E050[];
extern u8 D_8004E350[];
extern Slot D_8004E354[];
u8 save_update_profile(s32, Slot *);

void save_update_player_profile(s32 arg0) {
    if (save_update_profile(0, &D_8004E354[D_8004E050[arg0].slot])) {
        D_8004E350[D_8004E050[arg0].slot] = 0;
    }
}
