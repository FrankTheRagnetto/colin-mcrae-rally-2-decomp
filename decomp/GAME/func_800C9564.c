/* race_place_checkpoints - Works out where the timing points of the stage are: the marked points of the route, or in arcade races four points evenly spread round the lap. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 unk0, unk4, unk8, unkC, unk10; s32 list[12]; u8 unk44, unk45, unk46; } S;
typedef struct { s32 a, b, c; } R;
extern S D_800E2530;
extern s32 D_800E253C;
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
s32 trk_get_route_point_count(void);
R *trk_get_route_point(s32);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);

void race_place_checkpoints(void) {
    s32 n, i, r, t;

    D_800E2530.unkC = 0;
    D_800E2530.unk8 = trk_get_route_point_count();
    if (D_800E2530.unk8 != 0) {
        n = 0;
        for (i = 0; i < D_800E2530.unk8; i++) {
            if (trk_get_route_point(i)->c & 1) {
                D_800E2530.list[n] = i << 16;
                n++;
            }
        }
        D_800E2530.unkC = n;
        if (race_is_arcade() || race_is_super_special_stage()) {
            D_800E2530.unk46 = 1;
        } else {
            D_800E2530.unk46 = 0;
        }
        if (race_is_arcade() || race_is_super_special_stage()) {
            if (race_is_arcade()) {
                D_800E253C = 4;
            } else {
                D_800E253C = 2;
            }
            D_800E2530.unk10 = D_800E2530.unkC;
            t = D_800E2530.unkC << 16;
            if (race_is_arcade()) {
                r = math_div_fixed(D_800E2530.unk8 << 16, t);
                for (i = 0; i < D_800E2530.unkC; i++) {
                    D_800E2530.list[i] = (math_mul_fixed(i << 16, r) >> 16) << 16;
                }
            }
        }
        if (race_is_arcade() || race_is_super_special_stage()) {
            D_800E2530.unk44 = D_800E2530.unkC;
        } else {
            D_800E2530.unk44 = D_800E2530.unkC - 1;
        }
    }
}
