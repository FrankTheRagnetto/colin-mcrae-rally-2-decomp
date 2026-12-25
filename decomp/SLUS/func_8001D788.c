/* save_count_new_trophy - Adds one to the player's count of better trophies won since their profile was loaded. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 bits; u8 pad[0x2C]; } Slot; /* 0x30 */
typedef struct { u8 pad[0x19]; u8 count; u8 pad2[0x632]; } Car; /* 0x64C */
extern Slot D_8004E050[];
extern Car D_8004E354[];

void save_count_new_trophy(s32 arg0) {
    s32 car = (D_8004E050[arg0].bits >> 18) & 0xF;

    if (car != 0xF) {
        D_8004E354[car].count++;
    }
}
