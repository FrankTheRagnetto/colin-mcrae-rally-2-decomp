/* func_80039984 -  (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u16 p0[6]; u16 xC; u16 xE; } Sector;
typedef struct { s32 x0; s32 p4[3]; s16 x10, x12; s32 x14; s32 x18; } Cmd;
extern u8 D_8004A01C;
extern Sector *D_8004A024;
extern u8 D_8004A028;
extern u8 D_8004A029;
extern u8 D_8004A02A;
extern u8 D_80059725;
extern u8 D_8005972C[];
extern Cmd D_8005A05C;
s32 func_8003F95C(u8 *, s32);
s32 CdReadyCallback(s32);
void SpuSetCommonAttr(Cmd *);
void CdControlB(s32, u8 *, s32);

void func_80039984(u8 arg0) {
    s32 id;
    s32 chan;
    s32 cb;
    u8 flag;

    if (arg0 == 1) {
        func_8003F95C(D_8005972C, 8);
        id = D_8004A024->xC;
        chan = D_8004A024->xE;
        chan = (chan & 0x7C00) >> 10;
        if (id == 0x160 && chan == D_80059725) {
            flag = D_8004A02A;
            if (D_8004A028 != 0) {
                cb = CdReadyCallback(0);
                if (cb != (s32)func_80039984) {
                    CdReadyCallback(cb);
                }
                D_8005A05C.x0 = 0x2C0;
                D_8005A05C.x18 = arg0;
                D_8005A05C.x10 = 0;
                D_8005A05C.x12 = 0;
                SpuSetCommonAttr(&D_8005A05C);
                D_8004A01C &= 0x80;
                CdControlB(0xE, &D_8004A01C, 0);
            }
            D_8004A028 = 0;
            D_8004A029 = 0;
            if (flag) {
                D_8004A029 = 1;
            }
        }
    }
}
