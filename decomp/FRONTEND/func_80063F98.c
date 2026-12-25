/* save_set_player_typed_name - Stores the name a player is typing in their profile and marks the profile as needing to be saved. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad[0x2C]; } E;
typedef struct { u8 b[0x64C]; } Slot;
extern E D_8004E050[];
extern u8 D_8004E350[];
extern Slot D_8004E370[];
void strcpy();

void save_set_player_typed_name(s32 arg0) {
    strcpy(&D_8004E370[D_8004E050[(u8)arg0].slot]);
    D_8004E350[D_8004E050[(u8)arg0].slot] = 1;
}
