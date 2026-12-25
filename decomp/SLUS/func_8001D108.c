/* save_set_player_camera_view - Remembers a player's favourite camera view. For a guest or in the knock-out challenge it also becomes the view that new drivers start with. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u32 pad0; s32 unk4; u32 pad8; u32 b0 : 1; u32 b1 : 1; u32 bRest : 30; u32 pad10[45]; } A;
typedef struct { u32 b0 : 18; u32 b18 : 4; u32 b22 : 10; u32 pad4[11]; } B;
typedef struct { u8 pad0[0x14]; u32 b0 : 21; u32 b21 : 1; u32 b22 : 10; u8 pad18[0x3C]; s32 unk54; u8 pad58[0x5F4]; } C;
extern A D_8004DA28[];
extern B D_8004E050[];
extern u8 D_8004E350[];
extern C D_8004E354[];
u8 race_get_game_mode(void);
void cam_set_default_view(s32);

void save_set_player_camera_view(u8 arg0, s32 arg1) {
    s32 t;

    if (race_get_game_mode() == 4) {
        cam_set_default_view(arg1);
        D_8004DA28[arg0].unk4 = arg1;
        D_8004DA28[arg0].b1 = 1;
    } else {
        t = D_8004E050[arg0].b18;
        if (t != 0xF) {
            if (D_8004E354[t].b21) {
                cam_set_default_view(arg1);
            }
            D_8004E354[t].unk54 = arg1;
            D_8004E350[t] = 1;
        }
    }
}
