/* gfx_set_race_view_distances - Sets how wide and how far the race is seen. With a split screen the view gets wider, everything beyond 80 units is lost in haze and fewer pieces of scenery are drawn. It also flips the picture when the mirror cheat is on. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
extern s32 D_80049108;
extern s32 D_8004910C;
extern s32 D_80049110;
extern s32 D_80049114;
extern s32 D_8004911C;
extern s32 D_8004913C;
u8 race_is_taking_turns(void);
s32 race_is_cheat_on(s32);
s32 race_get_view_count(void);
void trk_set_full_scenery(s8);
void trk_set_max_visible_squares(s32);
s32 math_mul_fixed(s32, s32);
void func_800101A8(s32, s32);
void gfx_set_fog(s32, s32, s32 *);
void gfx_set_up_lens(s32, s32, s32, s32, s32, u8, s32);

void gfx_set_race_view_distances(s8 arg0) {
    s32 a = D_8004911C;
    s32 b = D_80049108;
    s32 c = D_8004910C;
    s32 d = D_80049110;
    s32 e = D_80049114;
    s32 n;
    u8 f;

    n = race_is_cheat_on(2);
    if (arg0 < 0) {
        f = 0;
        if (race_get_view_count() >= 2) {
            f = race_is_taking_turns() == 0;
        }
    } else {
        f = arg0;
    }
    if ((u8)f) {
        a = a * 2 / 3;
        b = b * 2 / 3;
        c = c * 2 / 3;
        d = d * 2 / 3;
        e = 0x500000;
    }
    gfx_set_up_lens(a, b, c, d, e, n, 0);
    gfx_set_fog(D_80049110, D_80049114, &D_8004913C);
    if ((u8)f) {
        trk_set_full_scenery(0);
        func_800101A8(math_mul_fixed(0x80000, 0x1C000), math_mul_fixed(0x40000, 0x1C000));
        trk_set_max_visible_squares(12);
    } else {
        trk_set_full_scenery(1);
        func_800101A8(math_mul_fixed(0x100000, 0x1C000), math_mul_fixed(0x40000, 0x1C000));
        trk_set_max_visible_squares(16);
    }
}
