/* trk_get_next_route_point - Gives the route point after a given one, going round to the first point on circuits. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 unk0; s32 unk4; s32 count; u8 padC[0x3A]; u8 wraps; } Track;
extern Track D_800E2530;

s32 trk_get_next_route_point(s32 arg0) {
    arg0++;
    if (arg0 == D_800E2530.count && D_800E2530.wraps != 0) {
        arg0 = 0;
    }
    return arg0;
}
