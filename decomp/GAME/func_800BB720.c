/* gfx_reset_car_shadows - Sets every car's shadow to its starting state; the separate dark patches under the wheels are switched on only for the first car, with a single view on screen. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 p0[0xF0]; s32 k; s32 v[4]; u8 p104[2]; u8 x106, x107; } Dash;
extern Dash *D_800D729C;
extern s32 D_800D72A0;
extern s32 D_800E1918[];
extern s32 D_800E1930[];
extern s32 D_800E1948[];
extern s32 D_800E1960[];
extern s32 D_800E1978[];
u8 race_get_game_mode(void);
u8 race_get_view_count(void);
s32 car_get_data_section(s32, s32);
s32 car_get(s32);

void gfx_reset_car_shadows(void) {
    s32 i, k;
    u8 on = 1;

    if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7) on = 1;
    if (on) {
        for (i = 0; i < D_800D72A0; i++) {
            D_800D729C[i].x106 = 1;
            D_800D729C[i].x107 = 0;
            if (i == 0 && race_get_view_count() == 1) D_800D729C[0].x107 = 1;
            D_800D729C[i].k = 0x9999;
            for (k = 0; k < 4; k++) D_800D729C[i].v[k] = 0x10000;
        }
    } else {
        for (i = 0; i < D_800D72A0; i++) {
            D_800D729C[i].x106 = 0;
            D_800D729C[i].x107 = 1;
            D_800D729C[i].k = 0x9999;
            for (k = 0; k < 4; k++) D_800D729C[i].v[k] = 0x10000;
        }
    }
    for (i = 0; i < D_800D72A0; i++) {
        s32 t = car_get_data_section(car_get(i), 1);
        D_800E1918[i] = t; t += 1;
        D_800E1960[i] = t; t += 3;
        D_800E1948[i] = t; t += 4;
        D_800E1978[i] = t; t += 4; k = D_800E1918[i];
        D_800E1930[i] = t;
    }
}
