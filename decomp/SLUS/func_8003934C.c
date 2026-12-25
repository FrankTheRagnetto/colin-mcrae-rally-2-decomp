/* func_8003934C -  (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 unk0, unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20; } S;
extern s32 D_80048990[];
extern s32 D_800489A8[];
extern volatile S D_80049FCC;
extern volatile s32 D_80049FD8;
extern s32 D_8004A010;
void func_80039008(void);
void func_8003927C(void);
void CdControlF_v4(s32, u8 *);
s32 CdControl_v4(s32, u8 *, u8 *);
s32 CdPosToInt(u8 *);
s32 VSync_v3(s32);
void puts(void *);
s32 CdSyncCallback(s32);
void CdDataCallback(void (*)(void));
void CdReadyCallback(void (*)(void));
s32 func_8003F99C(void);
u8 *func_8003F9AC(void);
void func_8003F9BC(void);
s32 func_8003F9DC(void);

s32 func_8003934C(s32 arg0) {
    u8 buf[8]; volatile s32 *p; s32 n, k; volatile S *q; s32 v; 
    #define XX D_80049FCC.

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (D_8004A010 & 1) {
        CdDataCallback(0);
    }
    if (func_8003F99C() & 0x10) {
        if (!(VSync_v3(-1) & 0x3F)) {
            puts(D_80048990);
        }
        CdControlF_v4(1, 0);
        XX unk1C = VSync_v3(-1);
        XX unk14 = -1; return XX unk14;
    }
    if (arg0 != 0) {
        puts(D_800489A8);
        CdControl_v4(9, 0, 0);
        if (CdControl_v4(2, func_8003F9AC(), 0) == 0) {
            goto fail;
        }
    }
    func_8003F9BC();
    p = &D_80049FD8;
    v = *p; buf[0] = v;
    v &= 0xFF; if (v != func_8003F9DC() || (arg0 | ((v & 0x100) & (s32)p)) != 0) {
        if (CdControl_v4(0xE, buf, 0) == 0) {
fail: return XX unk14 = -1; } }

    XX unk20 = CdPosToInt(func_8003F9AC());
    CdReadyCallback(func_80039008);
    if (D_8004A010 & 1) {
        CdDataCallback(func_8003927C);
    }
    XX unk8 = XX unk4;
    CdControlF_v4(6, 0);
    XX unk14 = XX unk0;
    XX unk18 = VSync_v3(-1);
    
 end: return XX unk14;
}
