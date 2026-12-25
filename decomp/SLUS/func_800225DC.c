/* save_insert_rally_record - Puts a player's finished rally into the top five of that country and difficulty if it is good enough (better place first, then shorter time), moving the others down. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 name[4]; u32 a:6; u32 b:1; u32 kind:4; u32 car:4; u32 rest:17; u32 time; } Row;
typedef struct { u8 p0[0xB4]; Row rows[8][3][5]; } Save;
typedef struct { u32 kind:4; u32 mid:6; u32 car:4; u32 rest:18; u32 time; } Run;
typedef struct { s32 f0, f4, f8, fC, f10, f14; } Sel;
extern Sel D_80050584;
Save *save_get_records_table(void);
s32 race_get_player_car(s32);
s32 race_get_player_gearbox(s32);
void *race_get_player_results(s32);
void save_copy_rally_record(Row *, Row *);
Run *race_get_player_rally_result(s32);
u8 *strcpy(u8 *, u8 *);

s32 save_insert_rally_record(s32 arg0, s32 arg1, u8 *arg2) {
    Run *run;
    Row *rows, *p;
    Save *save;
    s32 i, j, better, ret, id;

    race_get_player_results(arg1);
    run = race_get_player_rally_result(arg1);
    save = save_get_records_table();
    ret = 0;
    better = 0;
i = 0; rows = save->rows[D_80050584.f8][D_80050584.f10];
    for (; i < 5; i++) { id = 0;
        if (run != 0) {
            if (run->kind < rows[i].kind) better = 1;
            if (run->kind == rows[i].kind && run->time < rows[i].time) better = 1;
            if (better) {
            for (j = 4; j > i; j--) { Row *q = &rows[j - 1]; save_copy_rally_record(&rows[j], q); } strcpy(rows[i].name, arg2); id = arg1 & 0xFF; rows[i].a = race_get_player_car(id); rows[i].b = race_get_player_gearbox(id); rows[i].kind = run->kind; rows[i].time = run->time; rows[i].car = run->car;

               if (i == 0) {
                    ret |= 1;
                } else {
                    ret |= 2;
                }
                break;
            }
        }
    }
    return ret;
}

