/* save_assign_profile_slot - Gives a player one of the four profile places in memory: the one asked for, or a free one, or else the least used, or the oldest if all were used equally. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 car : 6; u32 a : 12; u32 team : 4; u32 b : 3; u32 gear : 1; u32 c : 6; u8 pad[0x2C]; } Player;
typedef struct { u8 pad0[0x10]; s8 name[4]; u32 d : 21; u32 cpu : 1; u32 e : 10; u8 pad18[0x38]; u32 car : 5; u32 f : 1; u32 gear : 1; u32 skill : 8; u32 g : 17; u8 pad54[0x5F8]; } Team;
extern Player D_8004E050[];
extern Team D_8004E354[];
extern u32 D_8004FC84[];
u32 sys_get_clock_hundredths(void);

void save_assign_profile_slot(s32 n, s32 t) {
    s32 q[4];
    s32 i, pick, cnt, best;
    u32 j, first, min, max, now, d;
    u8 v;
    u8 used, same;

    if (D_8004E050[n].team == 15) {
        if (t != -1) {
            D_8004E050[n].team = t;
            D_8004E050[n].car = D_8004E354[t].car;
            D_8004E050[n].gear = D_8004E354[t].gear;
            return;
        }
        pick = -1;
        for (i = 0; i < 4; i++) {
            if (D_8004E354[i].name[0] == 0 || D_8004E354[i].cpu) {
                pick = i;
                break;
            }
        }
        if (pick != -1) {
            for (i = 0; i < n; i++) {
                if (D_8004E050[i].team == pick) pick = -1;
            }
        }
        if (pick != -1) {
            best = pick;
        } else {
            cnt = 0;
            for (i = 0; i < 4; i++) {
                used = 0;
                q[cnt] = -1;
                for (j = 0; j < 16; j++) {
                    if (D_8004E050[j].team == i) {
                        used = 1;
                        break;
                    }
                }
                if (!used) q[cnt++] = i;
            }
            same = 1;
            min = 0xFF;
            first = D_8004E354[q[0]].skill;
            for (i = 0; i < cnt; i++) {
                v = D_8004E354[q[i]].skill;
                if (first != v) same = 0;
                if (min >= v) {
                    min = v;
                    best = q[i];
                }
            }
            now = sys_get_clock_hundredths();
            if (same) {
                max = 0;
                for (i = 0; i < cnt; i++) {
                    d = now - D_8004FC84[q[i]];
                    if (d >= max) {
                        max = d;
                        best = q[i];
                    }
                }
            }
        }
        D_8004E050[n].team = best;
        D_8004FC84[D_8004E050[n].team] = sys_get_clock_hundredths();
    }
}
