/* gfx_start_weather - Gets the weather ready at the start of a race: the changes along the route, the look of raindrops and snowflakes, the wind direction, the first drops in the air, the lightning timer and the sun's direction. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 pad[0x20]; s16 w; u8 h; } Tex;
typedef struct { Tex *tex; Col c[3]; u8 uv[6]; } Mat;
typedef struct { s32 x0, y0, x1, y1; Col c; } Box;
typedef struct { s32 x, y, z, w; } V4;
typedef struct { V4 a, b; } V8;
typedef struct { u8 pad[0xC]; Box b; } Win;
typedef struct { s32 x, y; s16 n; } Cur;
extern V8 D_800E3CB0;
extern Box D_800E3D18;
extern s32 D_800E3D38;
extern Mat D_800E3D3C;
extern Box D_800E3F84;
extern Cur D_800E4230;
extern s8 D_800E423C;
extern Tex *D_800E4254;
extern Box D_800E426C;
u8 track_is_night(void);
void gfx_reset_weather_changes(void);
void gfx_init_precipitation(void);
void gfx_update_sun_direction(void);

void gfx_start_weather(void) {
    Col a, b;

    D_800E423C = 1;
    gfx_reset_weather_changes();
    D_800E3D38 = 0x10000;
    if (track_is_night() == 0) {
        a.r = 0x14;
        a.g = 0x14;
        a.b = 0x14;
        a.a = 1;
    }
    b.r = 0x14;
    b.g = 0x14;
    b.b = 0x14;
    b.a = 1;
    D_800E3D3C.tex = D_800E4254;
    D_800E3D3C.c[0] = b;
    D_800E3D3C.c[1] = a;
    D_800E3D3C.c[2] = a;
    D_800E3D3C.uv[0] = D_800E4254->w / 2;
    D_800E3D3C.uv[1] = 0;
    D_800E3D3C.uv[2] = D_800E4254->w / 8;
    D_800E3D3C.uv[3] = D_800E4254->h - 1;
    D_800E3D3C.uv[4] = D_800E4254->w * 7 / 8;
    D_800E3D3C.uv[5] = D_800E4254->h - 1;
    D_800E426C.x0 = -0x2666;
    D_800E426C.y0 = 0x2666;
    D_800E426C.x1 = 0x2666;
    D_800E426C.y1 = -0x2666;
    ((Win *)((u8 *)&D_800E426C - 0xC))->b.c.r = 0x32;
    ((Win *)((u8 *)&D_800E426C - 0xC))->b.c.g = 0x32;
    ((Win *)((u8 *)&D_800E426C - 0xC))->b.c.b = 0x32;
    ((Win *)((u8 *)&D_800E426C - 0xC))->b.c.a = 1;
    D_800E3D18.x0 = -0xA3D;
    D_800E3D18.y0 = 0x11EB;
    D_800E3D18.x1 = 0xA3D;
    D_800E3D18.y1 = -0x11EB;
    D_800E3D18.c.a = 0x64;
    D_800E3F84.x0 = -0xF5C;
    D_800E3F84.y0 = 0xF5C;
    D_800E3F84.x1 = 0xF5C;
    D_800E3F84.y1 = -0xF5C;
    D_800E3F84.c.a = 0xAA;
    D_800E3CB0.a.x = 0xB4FD;
    D_800E3CB0.a.y = 0;
    D_800E3CB0.a.z = -0xB4FD;
    D_800E3CB0.b.x = 0;
    D_800E3CB0.b.y = 0;
    D_800E3CB0.b.z = 0;
    D_800E3CB0.b.w = 0;
    gfx_init_precipitation();
    D_800E4230.x = 0;
    D_800E4230.y = 0;
    D_800E4230.n = -1;
    gfx_update_sun_direction();
}
