/* save_get_card_profile_entry - Finds one line of the list of saved profiles on a memory card: the player's three-letter name and date. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern u8 D_8004FC94[];

u8 *save_get_card_profile_entry(s32 arg0, s32 arg1) {
    s32 a = arg0 * 0xB4;
    s32 b = arg1 * 0xC;
    b += (s32)D_8004FC94;
    return (u8 *)(a + b);
}
