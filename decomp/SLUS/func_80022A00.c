/* save_store_arcade_lap_record - When an arcade lap beats the lap record of that circuit, stores the new time, its checkpoint times and the driver's name, car and gearbox. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 name[4]; u32 id : 6, b6 : 1, t : 16, r : 9; } R;
typedef struct { u8 p[0x1210]; R rec[3][3]; u16 sp[3][3][6]; } B;
typedef struct { s32 f0, f4, f8, fC, f10, f14; } G;
typedef struct { u8 pad0[0x20]; u32 unk20; } Car;
typedef struct { s32 a, b; } Pair;
extern const Pair D_80048330;
extern G D_80050584;
extern s32 D_800505D4[];
B *save_get_records_table(void);
u8 *race_get_player_driver_name(u8);
s32 race_get_player_car(u8);
s32 race_get_player_gearbox(u8);
Car *race_get_player_results(s32);
u8 *strcpy(u8 *, u8 *);
void func_800CA078(s32);
s32 func_800CA160(void);
u16 func_800E8CDC(s32, s32);

s32 save_store_arcade_lap_record(s32 arg0, s32 arg1) {
    Car *c;
    B *b;
    u32 *t;
    u16 *sp;
    R *r;
    s32 i, j, k;

    c = race_get_player_results(arg1);
    b = save_get_records_table();
    j = D_80050584.f14;
    k = D_80050584.fC;
    func_800CA078(arg0);
    {
        Pair unused = D_80048330;
        s32 pad[2];

        t = &c->unk20;
        sp = b->sp[j][k];
        r = &b->rec[j][k];
    }
    if (t != NULL && *t < r->t) {
        r->t = *t;
        for (i = 0; i < 6; i++) {
            D_800505D4[i] = sp[i] = func_800E8CDC(arg0, i);
        }
        D_800505D4[func_800CA160()] = r->t;
        strcpy(r->name, race_get_player_driver_name(arg1));
        r->id = race_get_player_car(arg1);
        r->b6 = race_get_player_gearbox(arg1);
        return 1;
    }
    return 0;
}
