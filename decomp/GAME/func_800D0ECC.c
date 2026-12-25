/* trk_reset_weather - Puts the falling rain or snow and the road wetness back to their start-of-stage values for every view and every car. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { u8 p[0x58]; s32 f58, f5C, f60, f64, f68; u8 p2[0xC]; u8 f78; u8 p3[3]; } T;
typedef struct { s32 f0; u8 p[0x10]; s32 f14; } G;
extern G D_800E3CD0;
extern V *D_800E3D30;
extern T *D_800E422C;
extern u8 D_800E4258;
void gfx_set_rain_amount(s32, s32);

static inline void init1(T *t) { t->f78 = 0; t->f58 = t->f5C; }
void trk_reset_weather(void) {
    s32 i; s32 k; T *t; T *u; V *v;

    for (i = 0; i < D_800E4258; i++) {
        gfx_set_rain_amount(D_800E3CD0.f0, i);
        t = (T *)(i * 0x7C + (u32)D_800E422C); t->f78 = 0; t->f58 = t->f5C;
        D_800E422C[i].f64 = 0x10000; D_800E422C[i].f68 = 0x10000;
        v = &D_800E3D30[i]; v->x = v->y = 0; v->z = D_800E3CD0.f14;
    }
}

