/* save_insert_arcade_record - Puts a player's finished arcade series into the top five of that race group and difficulty, moving the others down; at equal place it favours fewer points, which looks like a slip. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 n; s32 unk4; s32 unk8; s32 unkC; s32 a; s32 b; } Cfg;
typedef struct { u32 min : 3; u32 r : 2; u32 sec : 6; u32 r2 : 21; s32 time; } Lap;
typedef struct { u8 name[4]; u32 car : 6; u32 man : 1; u32 min : 3; u32 sec : 6; u32 r : 16; s32 time; } Rec;
typedef struct { u8 a[0xFF4]; Rec r[8][3][5]; } Save;
typedef struct { u8 a[0x18]; Lap best; } Run;
extern Cfg D_80050584;
extern u8 D_80050637;
Save *save_get_records_table(void);
s32 race_get_player_car(u8);
s32 race_get_player_gearbox(u8);
Run *race_get_player_results(s32);
void save_copy_arcade_record(Rec *, Rec *);
u8 *strcpy(u8 *, u8 *);

s32 save_insert_arcade_record(s32 arg0, s32 arg1, u8 *arg2) {
    Lap *l;
    Rec *t, *r;
    s32 i, k;
    s32 ret;
    s32 better;

    l = &race_get_player_results(arg1)->best;
    r = save_get_records_table()->r[D_80050584.b][D_80050584.a];
    ret = 0;
    better = 0;
    i = 0;
    t = r;
loop:
    {
        if (l != 0) {
            if (l->min < r->min)
                better = 1;
            if (l->min == r->min && l->sec < r->sec)
                better = 1;
            if (better) {
                for (k = 4; k > i; k--) {
                    Rec *q = &t[k - 1];
                    save_copy_arcade_record(&t[k], q);
                }
                strcpy(r->name, arg2);
                do {
                    r->car = race_get_player_car(arg1);
                    r->man = race_get_player_gearbox(arg1);
                    r->min = l->min;
                    r->sec = l->sec;
                } while (0);
                r->time = l->time;
                if (i == 0)
                    ret |= 1;
                else
                    ret |= 2;
                D_80050637 = 1;
                goto done;
            }
        }
        i++;
        r++;
        if (i < 5)
            goto loop;
    }
done:
    return ret;
}
