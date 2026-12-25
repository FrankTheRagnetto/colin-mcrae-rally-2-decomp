/* trk_get_previous_route_point - Gives the route point before a given one, going round to the last point on circuits. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 unk0; s32 unk4; s32 count; u8 padC[0x3A]; u8 wraps; } Track;
extern Track D_800E2530;

s32 trk_get_previous_route_point(s32 arg0) {
    s32 r = arg0 - 1;

    if (arg0 == 0) {
        if (D_800E2530.wraps != 0) {
            return D_800E2530.count - 1;
        }
        r = 0;
    }
    return r;
}
