/* save_store_stage_record - If a stage time beats the overall record, stores it in the record table with the driver's name, car, type of gears and the times at each timing point. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 name[4]; u32 id : 6, b6 : 1, t : 16, r : 9; } R;
typedef struct { u8 p[0x654]; R rec[8][11]; u16 sp[8][11][10]; } B;
typedef struct { s32 f0, f4, f8, fC; } G;
extern G D_80050584;
extern s32 D_800505D4[];
extern u8 D_80050634;
B *save_get_records_table(void);
s32 race_get_player_car(u8);
s32 race_get_player_gearbox(u8);
void *race_get_player_results(s32);
u32 *race_get_player_stage_time_slot(s32);
u8 *strcpy(u8 *, u8 *);
u16 func_8006F8D4(s32, s32);

s32 save_store_stage_record(s32 arg0, s32 arg1, u8 *arg2) {
    u32 *t;
    B *b;
    u16 *sp;
    R *r;
    s32 i;

    race_get_player_results(arg1);
    t = race_get_player_stage_time_slot(arg1);
    b = save_get_records_table();
    sp = b->sp[D_80050584.f8][D_80050584.fC];
    r = &b->rec[D_80050584.f8][D_80050584.fC];
    if (t != NULL && *t < r->t) {
        strcpy(r->name, arg2);
        r->id = race_get_player_car(arg1);
        r->b6 = race_get_player_gearbox(arg1);
        r->t = *t;
        for (i = 0; i < 10; i++) {
            D_800505D4[i] = sp[i] = func_8006F8D4(arg0, i);
        }
        D_80050634 = 1;
        return 1;
    }
    return 0;
}
