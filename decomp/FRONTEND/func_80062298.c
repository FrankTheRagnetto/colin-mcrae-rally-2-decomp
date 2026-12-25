/* save_store_player_profile - Saves a player's profile to the memory card if it has changes and is not a guest's, then notes that it is up to date. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u32 a : 18; u32 grp : 4; u32 b : 10; u8 pad[0x2C]; } E;
typedef struct { u8 pad[0x14]; u32 a : 21; u32 on : 1; u32 b : 10; u8 pad2[0x634]; } G;
extern E D_8004E050[];
extern u8 D_8004E350[];
extern G D_8004E354[];
u8 save_write_new_profile(s32, G *);

u8 save_store_player_profile(s32 arg0) {
    u8 r = 1;

    if (!D_8004E354[D_8004E050[arg0].grp].on && D_8004E350[D_8004E050[arg0].grp]) {
        r = save_write_new_profile(0, &D_8004E354[D_8004E050[arg0].grp]);
        if (r) {
            D_8004E350[D_8004E050[arg0].grp] = 0;
        }
    }
    return r;
}
