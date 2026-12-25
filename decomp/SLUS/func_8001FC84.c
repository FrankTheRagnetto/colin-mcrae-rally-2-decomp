/* track_get_stage_weather - Gives the weather of a stage as two values, for its start and its end; arcade races use one fixed value for both. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y; } P;
typedef struct { u8 p[0x66C]; u32 lo : 30; u32 a : 2; u32 b : 2; u32 hi : 30; } Cfg;
extern s32 D_80049344[][3][3];
extern P D_8004FE24;
extern Cfg D_8004FE54;
extern P D_80050394[];
u8 race_get_difficulty(void);
u8 race_is_arcade(void);
u8 race_has_rival_cars(void);

P *track_get_stage_weather(s32 arg0) {
    s32 v;

    if (race_is_arcade()) {
        if (race_has_rival_cars()) {
            v = D_80049344[D_8004FE54.a][D_8004FE54.b][race_get_difficulty()];
        } else {
            v = D_80049344[D_8004FE54.a][D_8004FE54.b][0];
        }
        D_8004FE24.x = D_8004FE24.y = v;
        return &D_8004FE24;
    }
    return &D_80050394[arg0];
}
