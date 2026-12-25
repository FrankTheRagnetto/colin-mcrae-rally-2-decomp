/* trk_load_route - Sets up the stage's route when the track loads: counts its points, finds the finish and decides whether the stage is a loop driven in laps. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { s32 x, y, z, pad; } V;
typedef struct { s32 x, z; s32 flags; } P;
typedef struct { s32 a, b, c, d, e, f; } K;
extern P *D_800E2BA4;
extern u8 D_800E2BA8;
extern s32 D_800E2BAC;
extern s32 D_800E2BB0;
extern s16 D_800E2BDC[];
extern s16 D_800E2BE2;
extern s32 D_800E2BFC;
extern K D_800E2C00[];
u8 race_get_lap_count(void);
void sys_register_cleanup(void (*)(void), s32);
u32 cd_get_pack_item_size(void);
P *cd_take_next_pack_item(void);
void trk_get_route_point_position(s32, V *);
void trk_cleanup_route(void);
void trk_reset_route_search(void);

void trk_load_route(void) {
    V d;
    V a;
    V b;
    s32 i;
    P *p;

    p = cd_take_next_pack_item();
    D_800E2BA8 = 0;
    D_800E2BDC[0] = D_800E2BDC[1] = D_800E2BDC[2] = -1;
    D_800E2BE2 = 0;
    if (p == 0) {
        D_800E2BA4 = 0;
        D_800E2BAC = 0;
        D_800E2BB0 = 0;
    } else {
        D_800E2BA4 = p;
        D_800E2BAC = D_800E2BB0 = cd_get_pack_item_size() / 12;
        for (i = D_800E2BB0 - 1; i > 0; i--) {
            if (D_800E2BA4[i].flags & 1) {
                D_800E2BAC = i + 1;
                break;
            }
        }
        trk_get_route_point_position(0, &a);
        trk_get_route_point_position(D_800E2BAC - 1, &b);
        d.x = b.x - a.x;
        d.y = b.y - a.y;
        d.z = b.z - a.z;
        if (ABS(d.x) < 0x320000 && ABS(d.z) < 0x320000) {
            D_800E2BA8 = 1;
            D_800E2BFC = (D_800E2BAC * race_get_lap_count()) << 16;
        } else {
            D_800E2BFC = D_800E2BAC << 16;
        }
    }
    for (i = 0; i < 6; i++) {
        D_800E2C00[i].a = 0;
        D_800E2C00[i].b = 0;
        D_800E2C00[i].c = 0;
        D_800E2C00[i].d = 0;
    }
    trk_reset_route_search();
    sys_register_cleanup(trk_cleanup_route, 0);
}
