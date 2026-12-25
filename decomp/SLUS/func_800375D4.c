/* _padLoadActInfo - Sony library function (LIBPAD). */
typedef int s32; typedef unsigned char u8;
typedef struct {
    s32 x0; s32 x4; s32 x8; u8 p0[8]; void (*x14)(void); void (*x18)(void); u8 p1[0x2A];
    u8 x46; u8 x47; u8 x48; u8 x49; u8 p2[0x99]; u8 xE3; u8 p3[5]; u8 xE9;
} S;
extern s32 (*D_80049F30)(void);
void func_800376A8(void);
void func_80037750(void);

s32 _padLoadActInfo(S *arg0, s32 arg1) {
    s32 p; s32 q, r;

    if (arg1 == 0 || arg0->x4 != 0 || D_80049F30() != 0) {
        return 0;
    }
    arg0->x49 = 4; q = arg1 + 3; p = q >> 2; p *= 4; arg0->x0 = p; arg0->x46 = 1; arg0->x14 = func_800376A8; arg0->x18 = func_80037750; arg0->x47 = 0; arg0->x4 = p + ((arg0->xE3 + 1) >> 1) * 4; arg0->x8 = arg0->x4 + ((arg0->xE9 * 5 + 3) & 0xFFC); return 1;
}
