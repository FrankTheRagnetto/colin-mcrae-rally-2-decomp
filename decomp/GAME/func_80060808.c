/* car_add_mud_area - Adds one area of the car's paintwork to the list of places that can get muddy, and puts three browns into its colours. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { RECT a, b; s16 f10, f12, f14, f16; u8 f18, f19, f1A, f1B; } Rec;
typedef struct { u8 p[0x1A]; s16 f1A, f1C, f1E; } Fnt;
extern RECT D_8005AE40;
extern s32 D_800D6B2C;
extern Fnt D_800D8F88;
extern Rec D_800D8FB8[];

void car_add_mud_area(RECT *arg0, RECT *arg1) {
    if (D_800D6B2C < 0xC) {
        D_800D8FB8[D_800D6B2C].f19 = 0;
        D_800D8FB8[D_800D6B2C].f18 = 0;
        D_800D8FB8[D_800D6B2C].f10 = 0;
        D_800D8FB8[D_800D6B2C].f14 = 0;
        if (arg0 != NULL && arg0->w > 0 && arg0->h > 0) {
            D_800D8FB8[D_800D6B2C].a = *arg0;
            D_800D8FB8[D_800D6B2C].b = *arg1;
            D_800D8FB8[D_800D6B2C].f19 = 1;
            if (arg1 != NULL) {
                RECT r = D_8005AE40;
                StoreImage(arg1, &D_800D8F88);
                func_80028448(0);
                D_800D8F88.f1A = 0x216D;
                D_800D8F88.f1C = 0x10C8;
                D_800D8F88.f1E = 0x885;
                r.x = arg1->x;
                r.y = arg1->y;
                LoadImage(&r, &D_800D8F88);
                func_80028448(0);
            }
        }
        D_800D6B2C++;
    }
    car_set_mud_limits();
}
