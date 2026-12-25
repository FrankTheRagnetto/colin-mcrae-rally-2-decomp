/* save_store_best_stage_time - Stores a player's stage time in their own record book if it is their fastest there, with the car and type of gears used. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 a, b, c, d; s16 x, y, z; } Rec;
typedef struct { s32 n; s32 unk4; s32 unk8; s32 unkC; s32 unk10; } Cfg;
typedef struct { u32 car : 6; u32 man : 1; u32 used : 1; u32 day : 5; u32 rest : 19; u32 time; } Slot;
typedef struct { u8 h[0x150]; Slot s[8][12]; } Save;
extern Cfg D_80050584;
extern Rec D_80050604[];
s32 race_get_player_car(u8);
s32 race_get_player_gearbox(u8);
void save_mark_profile_changed(s32);
u32 *race_get_player_stage_time_slot();
void save_copy_stage_time(u32 *, u32 *);
s32 rand(void);

s32 save_store_best_stage_time(s32 arg0, Save *arg1) {
    u32 *t;
    Slot *s;
    u32 *tm;
    Cfg *c;

    t = race_get_player_stage_time_slot(arg0);
    c = &D_80050584;
    s = &arg1->s[c->unk8][c->unkC];
    tm = &s->time;
    if (t != 0) {
        if (*t < s->time || !s->used) {
            s->used = 1;
            s->day = rand();
            save_copy_stage_time(tm, t);
            s->car = race_get_player_car(arg0);
            s->man = race_get_player_gearbox(arg0);
            save_mark_profile_changed(arg0);
            D_80050604[arg0].a = 1;
            return 1;
        }
        return 0;
    }
    return 0;
}
