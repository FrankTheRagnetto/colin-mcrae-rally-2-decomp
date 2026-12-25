/* car_check_visible - Works out whether a rival-race car is out of sight in each player's view: more than 30 metres from the camera or behind it. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 b[0x54]; } M;
typedef struct { s32 p0; u8 *mode; } Game;
typedef struct { u8 p0[0x2A4]; V pos; u8 p1[0xAF3 - 0x2B0]; u8 off[2]; u8 all; } Car;
extern M D_800DACEC[];
s32 math_dot_product(V *, V *);
u8 race_get_view_count(void);
u8 race_has_rival_cars(void);
void math_get_matrix_position(V *, M *);
void math_get_matrix_z_axis(V *, M *);
Game *race_get_state_table(void);

void car_check_visible(Car *arg0) {
    V d, pos, dir;
    s32 i, n, cnt;

    arg0->all = 0;
    arg0->off[1] = 0;
    arg0->off[0] = 0;
    if (race_has_rival_cars() && *race_get_state_table()->mode != 8 && *race_get_state_table()->mode != 7 && *race_get_state_table()->mode != 10) {
        n = race_get_view_count();
        cnt = 0;
        for (i = 0; i < n; i++) {
            math_get_matrix_position(&pos, &D_800DACEC[i]);
            math_get_matrix_z_axis(&dir, &D_800DACEC[i]);
            if (arg0->off[i] == 0) {
                d.x = arg0->pos.x - pos.x;
                d.y = arg0->pos.y - pos.y;
                d.z = arg0->pos.z - pos.z;
                if (__builtin_abs(d.x) > 0x1E0000 || __builtin_abs(d.y) > 0x1E0000 || __builtin_abs(d.z) > 0x1E0000) {
                    arg0->off[i] = 1;
                } else if (math_dot_product(&d, &d) > 0x3840000) {
                    arg0->off[i] = 1;
                }
                if (arg0->off[i] == 0) {
                    if (math_dot_product(&d, &dir) < 0) arg0->off[i] = 1;
                }
            }
            if (arg0->off[i]) cnt++;
        }
        if (cnt == n) arg0->all = 1;
    }
}
