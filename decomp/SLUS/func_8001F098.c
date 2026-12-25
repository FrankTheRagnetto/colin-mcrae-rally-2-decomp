/* race_draw_knockout_bracket - Sets up a new knockout tournament: empties all duels, draws at random who meets whom, and adds computer drivers to fill the free places if they are wanted. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 5; u32 b : 5; u32 c : 1; u32 d : 2; u32 e : 19; } Bf;
typedef struct { union { Bf f; u32 w; } u; s32 x, y; } Match;
typedef struct {
    u8 pad[0x678];
    u32 size : 3; u32 round : 3; u32 p6 : 3; u32 leg : 3; u32 cur : 4; u32 p16 : 16;
    Match m1, m2[2], m4[4], m8[8];
} Cup;
extern Cup D_8004FE54;
u8 race_get_player_count(void);
u8 race_get_knockout_computer_level(void);
void race_set_computer_entry(u8, u8);
s32 rand(void);
#define CLEAR(m) (m).u.f.c = 0; (m).x = 0; (m).y = 0; (m).u.f.d = 0; (m).u.f.a = 31; (m).u.f.b = 31
#define SORT(m) if ((m).u.f.a < race_get_player_count() && (m).u.f.b < race_get_player_count()) { \
    t = (m).u.f.a; u = (m).u.f.b; if (u < t) { (m).u.f.a = u; (m).u.f.b = t; } }
#define DRAW(arr, cnt) \
    if (race_get_knockout_computer_level()) n = cnt * 2; \
    for (k = 0; k < n; k++) { \
        if (k >= race_get_player_count()) race_set_computer_entry(k, extra++); \
        again = 1; \
        do { \
            r = rand() % (cnt * 2); \
            if (r & 1) { \
                if (arr[r / 2].u.f.b == 31) { arr[r / 2].u.f.b = k; again = 0; } \
            } else { \
                if (arr[r / 2].u.f.a == 31) { arr[r / 2].u.f.a = k; again = 0; } \
            } \
        } while (again); \
    }

static __inline__ s32 even(s32 v) { return v == v / 2 * 2; }

typedef struct { u32 a : 5; u32 b : 5; u32 r : 22; } Bits;
static __inline__ void swap(Match *p, Match *q) { s32 w = p->u.f.a; p->u.f.a = q->u.f.b; q->u.f.b = w; }

void race_draw_knockout_bracket(void) {
    s32 i, j, k, n, r, cnt;
    u8 extra;
    s32 t;
    u8 u;
    u8 again;
    s32 r2;

    extra = 0;
    D_8004FE54.cur = 0;
    D_8004FE54.leg = 1;
    switch (D_8004FE54.size) {
    case 4: D_8004FE54.round = 1; cnt = 8; break;
    case 3: D_8004FE54.round = 2; cnt = 4; break;
    case 2: D_8004FE54.round = 3; cnt = 2; break;
    case 1: D_8004FE54.round = 4; cnt = 1; break;
    }
    n = race_get_player_count();
    for (i = 0; i < 8; i++) { CLEAR(D_8004FE54.m8[i]); }
    for (i = 0; i < 4; i++) { CLEAR(D_8004FE54.m4[i]); }
    for (i = 0; i < 2; i++) { CLEAR(D_8004FE54.m2[i]); }
    CLEAR(D_8004FE54.m1);
    switch (D_8004FE54.size) {
    case 4:
        DRAW(D_8004FE54.m8, 8);
        break;
    case 3:
        DRAW(D_8004FE54.m4, 4);
        break;
    case 2:
        DRAW(D_8004FE54.m2, 2);
        break;
    case 1:
        if (race_get_knockout_computer_level()) n = 2;
        for (k = 0; k < n; k++) {
            if (k >= race_get_player_count()) race_set_computer_entry(k, extra++);
            again = 1;
            do {
                r2 = rand();
                if (r2 == r2 / 2 * 2) { 
                    if (D_8004FE54.m1.u.f.b == 31) { D_8004FE54.m1.u.f.b = k; again = 0; }
                } else {
                    if (D_8004FE54.m1.u.f.a == 31) { D_8004FE54.m1.u.f.a = k; again = 0; }
                }
            } while (again);
        }
        break;
    }
    for (i = 0; i < cnt; i++) {
        if (D_8004FE54.m8[i].u.f.a < race_get_player_count() && D_8004FE54.m8[i].u.f.b < race_get_player_count()) {
            for (j = i + 1; j < cnt; j++) {
                if (D_8004FE54.m8[j].u.f.a >= race_get_player_count() && D_8004FE54.m8[j].u.f.b >= race_get_player_count()) {
{ u32 w; s32 z; w = D_8004FE54.m8[j].u.w; D_8004FE54.m8[j].u.f.a = D_8004FE54.m8[i].u.f.b; if (w) t = 0; D_8004FE54.m8[i].u.f.b = w; } 
                 }
            }
        }
    }
    for (i = 0; i < 8; i++) { SORT(D_8004FE54.m8[i]); }
    for (i = 0; i < 4; i++) { SORT(D_8004FE54.m4[i]); }
    for (i = 0; i < 2; i++) { SORT(D_8004FE54.m2[i]); }
    SORT(D_8004FE54.m1);
}
