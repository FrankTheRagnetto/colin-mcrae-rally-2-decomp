/* snd_play_music - Starts a music track from the disc: stops the one playing, finds the file, picks one of the tracks woven together in it, sets the volume and starts streaming, repeating if asked. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x0; s32 p4[3]; s16 x10, x12; s32 x14; s32 x18; } Cmd;
extern u8 D_8004A01C;
extern u8 D_8004A028;
extern u8 D_8004A029;
extern u8 D_8004A02A;
extern u8 D_8004A02C[];
extern s32 D_8004A06C;
extern s32 D_8004A070;
extern s32 D_8004A074;
extern u8 D_8005970C[];
extern u8 D_80059724[];
extern Cmd D_8005A05C;
void func_80039984(u8);
s32 CdControlF_v4(s32, u8 *);
s32 VSync_v3(s32);
s32 CdReadyCallback(s32);
void SpuSetCommonAttr(Cmd *);
s32 CdControlB(s32, u8 *, s32);
void cd_find_file(u8 *, u8 *);
u8 *strcpy(u8 *, u8 *);

s32 snd_play_music(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    s32 cb;
    s32 vol;

    if (D_8004A028 != 0) {
        cb = CdReadyCallback(0);
        if (cb != (s32)func_80039984) {
            CdReadyCallback(cb);
        }
        D_8005A05C.x0 = 0x2C0;
        D_8005A05C.x18 = 1;
        D_8005A05C.x10 = 0;
        D_8005A05C.x12 = 0;
        SpuSetCommonAttr(&D_8005A05C);
        D_8004A01C &= 0x80;
        CdControlB(0xE, &D_8004A01C, 0);
    }
    D_8004A028 = 0;
    D_8004A029 = 0;
    cd_find_file(arg0, D_8005970C);
    switch (arg2) {
    case 8:
    case 0x10:
        D_8004A01C = 0x68;
        break;
    case 0x20:
        D_8004A01C = 0xE8;
        break;
    default:
        return 0;
    }
    CdControlB(0xE, &D_8004A01C, 0);
    VSync_v3(0);
    VSync_v3(3);
    D_8004A028 = 1;
    D_8004A029 = 0;
    D_8004A02A = arg4;
    D_8004A070 = arg2;
    D_8004A074 = arg3;
    D_8004A06C = arg1;
    strcpy(D_8004A02C, arg0);
    D_80059724[0] = 1;
    D_80059724[1] = arg3;
    CdControlF_v4(0xD, D_80059724);
    CdControlF_v4(6, D_8005970C);
    CdReadyCallback((s32)func_80039984);
    vol = arg1;
    if (vol < 0) {
        vol = 0;
    }
    if (vol > 0x10000) {
        vol = 0x10000;
    }
    D_8004A06C = vol;
    D_8005A05C.x0 = 0x2C0;
    D_8005A05C.x18 = 1;
    D_8005A05C.x12 = D_8005A05C.x10 = (vol * 0x3FFF) >> 16;
    SpuSetCommonAttr(&D_8005A05C);
    return 1;
}
