/* trk_get_car_reached_route_point - Gives the route point a car has reached, which can go one past the last point of the route; checkpoints and the after-finish driving use it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 q[0x14]; u16 a; u8 r[2]; } E; typedef struct { u8 q[0xABA]; s8 i; } S;
extern s32 D_800E2BAC; extern E D_800E2C00[];
u16 trk_get_car_reached_route_point(S *p) { if (D_800E2BAC == 0) return 0; return D_800E2C00[p->i].a; }
