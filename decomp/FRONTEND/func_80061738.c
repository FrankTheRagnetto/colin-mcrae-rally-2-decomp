/* save_set_player_name - Stores the three-letter name a player is typing. For a saved profile it also draws two new random numbers that help tell it from others with the same name. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, w; } Col;
typedef struct { Col c; u8 p4[8]; u32 f0:1; u32 f1:1; u32 f2:30; u8 p10[0xB4]; } A;
typedef struct { u32 lo:18; u32 slot:4; u32 hi:10; u8 p4[0x2C]; } B;
typedef struct { u8 p0[0x10]; Col c; u32 a:12; u32 b:4; u32 d:6; u32 e:6; u32 f:4; u8 p18[0x634]; } C;
extern A D_8004DA28[];
extern B D_8004E050[];
extern u8 D_8004E350[];
extern C D_8004E354[];
u8 race_get_game_mode(void);
s32 rand(void);

void save_set_player_name(u8 arg0, Col *arg1) {
    if (race_get_game_mode() == 4) {
        D_8004DA28[arg0].c.r = arg1->r;
        D_8004DA28[arg0].c.g = arg1->g;
        D_8004DA28[arg0].c.b = arg1->b;
        D_8004DA28[arg0].c.w = 0;
        D_8004DA28[arg0].f1 = 1;
    } else {
        s32 n = D_8004E050[arg0].slot;
        if (n != 0xF) {
            D_8004E354[n].c.r = arg1->r;
            D_8004E354[n].c.g = arg1->g;
            D_8004E354[n].c.b = arg1->b;
            D_8004E354[n].c.w = 0;
            D_8004E350[n] = 1;
            D_8004E354[n].b = rand();
            D_8004E354[n].e = rand();
        }
    }
}
