/* save_count_new_car - Adds one to the player's count of cars won since their profile was loaded. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad4[0x2C]; } Entry;
typedef struct { u8 pad0[0x18]; u8 count; u8 pad19[0x633]; } Slot;
extern Entry D_8004E050[];
extern Slot D_8004E354[];

void save_count_new_car(s32 arg0) {
    if (D_8004E050[arg0].slot != 0xF) {
        D_8004E354[D_8004E050[arg0].slot].count++;
    }
}
