/* gfx_change_screen_mode - Switches the screen to another mode: waits for the drawing to finish, resets the graphics chip, sets the new size and rebuilds the drawing limits of both pictures. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 a[3]; } DR;
typedef struct { s16 r[4]; u8 c[0x207C - 8]; } Buf;
typedef struct { s16 id; u8 a[0x5E]; Buf buf[2]; } Scr;
extern Scr *D_80049A00;
extern DR D_80050828[];
extern DR D_80050850[];
extern DR D_80050868[];
extern DR D_80050880[];

s32 gfx_change_screen_mode(s16 arg0) {
    s32 i;

    DrawSync_v2(0);
    VSync_v3(0);
    ResetGraph_v5(1);
    D_80049A00->id = arg0;
    gfx_set_video_mode(arg0 & 0xF);
    for (i = 0; i < 2; i++) {
        SetDrawArea_v3(&D_80050880[i], &D_80049A00->buf[i]);
        SetDrawArea_v3(&D_80050850[i], &D_80049A00->buf[i]);
        SetDrawOffset_v3(&D_80050868[i], &D_80049A00->buf[i]);
        SetDrawOffset_v3(&D_80050828[i], &D_80049A00->buf[i]);
    }
    return 1;
}
