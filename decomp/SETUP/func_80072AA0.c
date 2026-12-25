/* menu_load_stage_maps - Loads from the disc the maps for the current day of the rally: overview, one map per stage, the shape of each road and a rally picture, then keeps in memory only the part still needed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 a, b; } Pr;
typedef struct { s16 a, b; } Q;
typedef struct { s32 ptr; s32 n; u8 p[0x18]; } Slot;
typedef struct { u8 n; s32 f4; s32 t[4]; Slot slot[4]; Q q[4]; u8 id[4]; s32 cur; } G;
extern u8 D_80054B6C[];
extern u8 D_8005B6F8[];
extern s32 D_80077BBC;
extern u8 *D_80077DE0[];
extern Pr D_80077E00[][11];
extern G D_8007C86C;
extern s32 D_8007C918;
void *loading_get_main_folder(void);
u8 track_get_rally(void);
u8 track_get_stage(void);
u32 cd_get_loaded_size(void);
s32 gfx_load_picture(s32, s32);
s32 cd_take_next_pack_item(void);
s32 cd_open_pack(u8 *);
s32 menu_free_stage_maps(void);
void sprintf(u8 *, u8 *, ...);
void menu_fit_route_to_map(Slot *);
void menu_measure_route_length(Slot *);
void sys_resize_memory(s32, s32);
void sys_register_cleanup(s32 (*)(void), s32);

void menu_load_stage_maps(void) {
    s32 i, grp, t;

    D_8007C86C.n = 0;
    for (i = 0; i < 5; i++) {
        D_8007C86C.t[i] = 0;
        D_8007C86C.q[i].a = 0;
        D_8007C86C.q[i].b = 0;
    }
    grp = track_get_stage() >> 2;
    D_8007C86C.n = grp < 2 ? 4 : 3;
    sprintf(D_80054B6C, D_8005B6F8, loading_get_main_folder(), D_80077DE0[track_get_rally()], grp + 1);
    D_8007C918 = cd_open_pack(D_80054B6C);
    for (i = 0; i < 4; i++) {
        if (i < D_8007C86C.n) {
            D_8007C86C.id[i] = grp * 4 + i;
            D_8007C86C.q[i].a = D_80077E00[track_get_rally()][D_8007C86C.id[i]].a;
            D_8007C86C.q[i].b = D_80077E00[track_get_rally()][D_8007C86C.id[i]].b;
            D_8007C86C.slot[i].ptr = cd_take_next_pack_item();
            if (D_8007C86C.slot[i].ptr != 0) {
                D_8007C86C.slot[i].n = cd_get_loaded_size() / 28;
                menu_fit_route_to_map(&D_8007C86C.slot[i]);
                menu_measure_route_length(&D_8007C86C.slot[i]);
            }
        } else {
            cd_take_next_pack_item();
        }
    }
    t = cd_take_next_pack_item();
    D_8007C86C.f4 = gfx_load_picture(t, 0);
    for (i = 0; i < 4; i++) {
        if (i < D_8007C86C.n) {
            D_8007C86C.t[i] = gfx_load_picture(cd_take_next_pack_item(), 0);
        } else {
            cd_take_next_pack_item();
        }
    }
    D_80077BBC = gfx_load_picture(cd_take_next_pack_item(), 0);
    sys_resize_memory(D_8007C918, t - D_8007C918);
    sys_register_cleanup(menu_free_stage_maps, 0);
}
