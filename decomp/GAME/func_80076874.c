/* car_is_crossing_line - Tells whether a car is touching or crossing an invisible line, without bouncing off it. */
typedef unsigned char u8; typedef int s32;
extern u8 *D_800DA5B8;
extern s32 D_800DA5BC;
extern u8 D_800DA5C4;
extern u8 D_800DA5C5;
extern u8 D_800DA5C6;
extern u8 D_800DA5C7;
extern u8 D_800DA5C8;
u8 car_check_two_sided_wall();
u8 car_check_one_sided_wall();
void car_build_collision_box(s32, u8 *, u8 *, u8 *);
void car_find_corners_past_wall(void);

s32 car_is_crossing_line(u8 arg0) {
    s32 ok = 0;
    u8 r;

    if (arg0) {
        r = car_check_two_sided_wall(arg0);
    } else {
        r = car_check_one_sided_wall();
    }
    if (r) {
        u8 *car = D_800DA5B8;
        u8 *a = car + 0x31C;
        u8 *b = car + 0x2A4;
        car += 0x244;
        car_build_collision_box(D_800DA5BC, a, b, car);
        car_find_corners_past_wall();
        ok = 0;
        if (D_800DA5C5 && D_800DA5C6) {
            ok = 1;
        } else if (D_800DA5C5 || D_800DA5C6) {
            if (D_800DA5C7 != 4 || D_800DA5C4 != 0) {
                if (D_800DA5C8 == 4 && D_800DA5C4 != 0) {
                    ok = 1;
                }
            }
        }
    }
    return ok;
}
