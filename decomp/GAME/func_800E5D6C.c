/* ai_set_rival_start_revs - Rolls the dice for each rival's engine speed on the start line: about six in ten get almost full revs, the others none; at the green light it also puts them in first gear. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 p0[0x748]; s32 f748; u8 p1[0xC]; s32 f758; } Car;
extern Car *D_800DE5D0[];
extern volatile s32 D_800E73A0;
u8 race_get_difficulty(void);
u8 sys_is_attract_demo(void);
u8 race_get_view_count(void);
s32 rand(void);
void srand(s32);
u8 race_get_car_count(void);
void car_engage_first_gear(void *);
s32 math_mul_fixed(s32, s32);

void ai_set_rival_start_revs(u8 arg0, u8 arg1) {
    s32 i, r, v, half, seed;
    Car *c;

    if (!arg0 || arg1) {
        D_800E73A0 = rand();
    }
    if (sys_is_attract_demo()) {
        D_800E73A0 = 0;
    }
    srand(D_800E73A0); i = 0; half = 0x8000;
    rand(); for (; i < race_get_car_count(); i++) {
        v = 0x10000;
        r = rand();
        switch (race_get_difficulty()) {
        case 0:
            v = r * 2;
            break;
        case 2:
            if (i < 3) break;
        case 1:
            v = r + half;
            break;
        default:
            v = 0;
            break;
        }
        if (r >= 0x4CCD) {
            v = 0;
        } else {
            v = 0x10000 - v % 10;
        }
        if (i >= race_get_view_count()) {
            c = D_800DE5D0[i];
            c->f758 = math_mul_fixed(v, c->f748);
            if (arg0 && !arg1) {
                car_engage_first_gear(c);
            }
        }
    }
}
