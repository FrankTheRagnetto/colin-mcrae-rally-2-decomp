/* menu_fill_weather_forecast - Prepares the row of weather pictures for the map: the real weather at the start of the first stage, then the forecast for each stage, or a word in place of the picture where a flag is set. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 p0[0x4C]; u8 f4C, f4D, f4E, f4F; } Ent;
typedef struct { u8 p0[0x1C]; u8 val[0x14]; u8 n; } List;
typedef struct { u8 a; u8 p[7]; } T8;
typedef struct { u8 a; u8 p[3]; } T4;
extern s32 D_8007C868;
extern List D_8007C928;
extern Ent D_8007C95C[];
T4 *trk_get_stage_forecast(s32);
T8 *track_get_stage_weather(s32);
u8 *trk_get_forecast_fog_flag(s32);

void menu_fill_weather_forecast(void) {
    T4 *t4;
    T8 *t8;
    s32 first, last, i, k;

    t4 = trk_get_stage_forecast(0);
    t8 = track_get_stage_weather(0);
    first = D_8007C95C[0].f4C;
    last = D_8007C95C[D_8007C868 - 1].f4C;
    D_8007C928.n = last - first + 2;
    if (*trk_get_forecast_fog_flag(first) != 0) {
        D_8007C928.val[0] = 100;
    } else {
        D_8007C928.val[0] = t8[first].a;
    }
    k = 1;
    for (i = first; i <= last; i++) {
        if (*trk_get_forecast_fog_flag(first) != 0) {
            D_8007C928.val[k] = 100;
        } else {
            D_8007C928.val[k] = t4[i].a;
        }
        k++;
    }
}
