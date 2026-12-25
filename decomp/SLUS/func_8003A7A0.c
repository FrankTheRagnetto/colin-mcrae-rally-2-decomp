/* _SpuInit - Sony library function (LIBSPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004A104;
extern s32 D_8004A108;
extern s32 D_8004A10C;
extern s32 D_8004A110;
extern s32 D_8004A114;
extern M2C_UNK D_8004A11C;
extern s32 D_8004A12C;
extern s32 D_8004A130;
extern u16 D_8004A134[24];
extern s32 D_8004A164;
extern s32 D_8004B74C;
extern s32 D_8004B790;
extern s32 D_8004B794;
extern s32 D_8004B798;
extern s32 D_8004B7A0;

void _SpuInit(s32 arg0) {
    s32 i;

    ResetCallback();
    _spu_init(arg0);
    if (arg0 == 0) {
        for (i = 0; i < 24; i++) {
            D_8004A134[i] = 0xC000;
        }
    }
    SpuStart();
    D_8004A10C = 0;
    D_8004A110 = 0;
    M2C_FIELD(&D_8004A11C, s32 *, 0) = 0;
    M2C_FIELD(&D_8004A11C, s16 *, 4) = 0;
    M2C_FIELD(&D_8004A11C, s16 *, 6) = 0;
    M2C_FIELD(&D_8004A11C, s32 *, 8) = 0;
    M2C_FIELD(&D_8004A11C, s32 *, 0xC) = 0;
    D_8004A114 = D_8004B7A0;
    _spu_FsetRXX(0xD1, D_8004B7A0, 0);
    D_8004B790 = 0;
    D_8004B794 = 0;
    D_8004B798 = 0;
    D_8004A108 = 0;
    D_8004B74C = 0;
    D_8004A104 = 0;
    D_8004A130 = 0;
    D_8004A12C = 0;
    D_8004A164 = 0;
}
