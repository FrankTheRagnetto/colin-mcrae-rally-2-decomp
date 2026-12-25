/* trk_list_rally_weathers - Makes a sorted list, without repeats, of the kinds of weather the current rally can have, for the weather choice in the menu. */
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 20; u32 set : 5; u32 b : 7; } Cfg;
extern u32 D_800493B0[][30];
extern s32 D_8004FE2C;
extern u32 D_8004FE30[];
extern Cfg D_800504C0;

void trk_list_rally_weathers(void) {
    s32 i, j, p;
    u32 v;
    u32 *t;

    D_8004FE2C = 1;
    t = D_800493B0[D_800504C0.set];
    D_8004FE30[0] = t[0];
    for (i = 0; i < 30; i++) {
        p = -1;
        v = t[i];
        for (j = 0; j < D_8004FE2C; j++) {
            if (D_8004FE30[j] >= v) {
                p = j;
                j = D_8004FE2C;
            }
        }
        if (p == -1) {
            D_8004FE30[D_8004FE2C] = v;
            D_8004FE2C++;
        } else if (D_8004FE30[p] != v) {
            for (j = 7; j >= p; j--)
                D_8004FE30[j + 1] = D_8004FE30[j];
            D_8004FE30[p] = v;
            D_8004FE2C++;
        }
    }
}
