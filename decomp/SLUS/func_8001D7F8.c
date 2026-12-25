/* save_count_new_record - Adds one to the player's count of records broken since their profile was loaded. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 w; u8 pad[0x2C]; } A;
typedef struct { u8 p[0x1A]; u8 unk1A; u8 q[0x64C - 0x1B]; } B;
extern A D_8004E050[]; extern B D_8004E354[];
void save_count_new_record(s32 i) { s32 t = (D_8004E050[i].w >> 18) & 0xF; if (t != 0xF) D_8004E354[t].unk1A++; }
