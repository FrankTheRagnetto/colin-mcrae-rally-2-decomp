/* race_fill_next_knockout_round - Moves the winners of the knockout duels into the pairs of the next round, up to the final, with the lower-numbered player first when both are human. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u32 a : 5; u32 b : 5; u32 c : 1; u32 win : 2; u32 rest : 19; s32 t[2]; } Match;
typedef struct { u8 p[0x67C]; Match fin; Match semi[2]; Match quart[4]; Match first[8]; } T;
extern T D_8004FE54;
u8 race_get_player_count(void);

#define ORDER(M) \
    if (M.a < race_get_player_count() && M.b < race_get_player_count()) { \
        if (M.a > M.b) { \
            a = M.a; \
            M.a = M.b; \
            M.b = a; \
        } \
    }

void race_fill_next_knockout_round(void) {
    s32 i;
    u8 a;

#define ADV(SRC, DST, N) \
    for (i = 0; i < N; i++) { \
        if (SRC[i].win != 0) { \
            if (SRC[i].win == 1) { \
                if (i & 1) DST.b = SRC[i].a; \
                else DST.a = SRC[i].a; \
            } else { \
                if (i & 1) DST.b = SRC[i].b; \
                else DST.a = SRC[i].b; \
            } \
        } \
    }
    ADV(D_8004FE54.first, D_8004FE54.quart[i / 2], 8)
    for (i = 0; i < 4; i++) { ORDER(D_8004FE54.quart[i]) }
    ADV(D_8004FE54.quart, D_8004FE54.semi[i / 2], 4)
    for (i = 0; i < 2; i++) { ORDER(D_8004FE54.semi[i]) }
    ADV(D_8004FE54.semi, D_8004FE54.fin, 2)
    { ORDER(D_8004FE54.fin) }
}
