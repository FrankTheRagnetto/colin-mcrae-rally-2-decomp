/* car_restore_clean_body - Makes the bodywork of the car in the service area look new: puts every point of its shape back in place and the windows and lamps back to unbroken. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { s16 x, y, z, nz, nx, ny; } Vtx;
typedef struct { s32 a, b; Vtx *vtx; } Mesh;
typedef struct { s16 x, y, z; s8 nx, ny, nz; u8 p[7]; } Src;
typedef struct { Mesh *mesh[30]; Src *src[30]; u8 p0[0x24C - 0xF0]; u16 n[15]; u8 cnt; u8 done[15]; u8 on; } Set;
extern Set D_8007A150[];
u8 gfx_enable_background_fill(u8);
void gfx_redisplay_last_frame(void);
void func_8002A944(s32);
void car_set_service_glass_state(s32, s32, s32);

void car_restore_clean_body(s32 arg0) {
    u8 old;
    s32 i, j;
    Set *s;
    V p, n;

    old = gfx_enable_background_fill(0);
    if (old) {
        func_8002A944(0);
        gfx_redisplay_last_frame();
    }
    s = &D_8007A150[arg0];
    if (s->on) {
        for (i = 0; i < s->cnt; i++) {
            for (j = 0; j < s->n[i]; j++) {
                p.x = s->src[i][j].x << 11;
                p.y = s->src[i][j].y << 11;
                p.z = s->src[i][j].z << 11;
                s->mesh[i]->vtx[j].x = p.x / 2048;
                s->mesh[i]->vtx[j].y = p.y / 2048;
                s->mesh[i]->vtx[j].z = p.z / 2048;
                n.x = s->src[i][j].nx << 9;
                n.y = s->src[i][j].ny << 9;
                n.z = s->src[i][j].nz << 9;
                s->mesh[i]->vtx[j].nx = n.x / 16;
                s->mesh[i]->vtx[j].ny = n.y / 16;
                s->mesh[i]->vtx[j].nz = n.z / 16;
            }
            s->done[i] = 1;
        }
        for (i = 0; i < 8; i++) {
            car_set_service_glass_state(arg0, 0, i);
        }
        gfx_enable_background_fill(old);
        if (old) {
            func_8002A944(0);
            gfx_redisplay_last_frame();
        }
    }
}
