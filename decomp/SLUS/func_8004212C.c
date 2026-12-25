/* MemCardStart - Sony library function (LIBMCRD). */
typedef unsigned char u8; typedef int s32;
typedef struct { volatile s32 x0, x4, x8; s32 xC, x10, x14; s32 p18[11]; s32 x44, x48, x4C, x50; volatile s32 x54; } S;
extern S D_8005A8CC;
void func_80043418(void);
void UserFuncInit(void);
void _card_start(void);
void VSyncCallbacks(s32, void (*)(void));

void MemCardStart(void) {
    D_8005A8CC.xC = 0;
    D_8005A8CC.x44 = 0;
    UserFuncInit();
    D_8005A8CC.x0 = 0;
    D_8005A8CC.x4 = 0;
    D_8005A8CC.x8 = 0;
    D_8005A8CC.x54 = 0;
    D_8005A8CC.x50 = D_8005A8CC.x54;
    D_8005A8CC.x14 = -1;
    D_8005A8CC.x4C = 1;
    D_8005A8CC.x48 = 1;
    _card_start();
    VSyncCallbacks(7, func_80043418);
}
