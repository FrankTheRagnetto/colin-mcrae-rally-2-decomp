/* save_get_player_profile - Finds the saved profile of the player in a given starting place, or nothing if that player has none. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 w; u8 pad[0x2C]; } A; typedef struct { u32 a:18,b:4,c:10; u8 pad[0x2C]; } AB;
typedef struct { u8 p[0x64C]; } B; extern B D_8004E354[];
extern AB D_8004E050[]; B *save_get_player_profile(s32 i) { s32 t = D_8004E050[i].b; if (t != 0xF) return &D_8004E354[t]; return 0; }
