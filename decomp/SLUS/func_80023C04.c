/* race_rank_rally_standings - Works out each competitor's place in the overall rally table from the sorted order; if a human player and a computer driver have the same time, the human goes ahead. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { s8 order[16]; s8 rank[16]; s32 score[16]; } Tab;
extern Tab D_800506C0;
s32 race_get_player_count(void);

void race_rank_rally_standings(void) {
    s32 i, j, a, b;

    for (i = 0; i < 16; i++) {
        D_800506C0.rank[D_800506C0.order[i]] = i;
    }
    for (i = 0; i < 16; i++) {
        for (j = i + 1; j < 16; j++) {
            a = D_800506C0.order[i];
            b = D_800506C0.order[j];
            if (D_800506C0.score[a] != D_800506C0.score[b]) {
                break;
            }
            if (16 - b <= (u8)race_get_player_count() && 16 - a > (u8)race_get_player_count()) {
                D_800506C0.rank[a] = j;
                D_800506C0.rank[b] = i;
                D_800506C0.order[i] = b;
                D_800506C0.order[j] = a;
            }
        }
    }
}
