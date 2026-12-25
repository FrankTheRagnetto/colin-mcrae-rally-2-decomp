/* ai_set_rival_slowdown - Works out how often and how many times a head-to-head rival must be held back so that its recorded run ends with the finish time planned for it. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { u8 p0[0xB4]; s8 a[10][16]; s8 b[10][16]; u8 p1[0x200 - 0x1F4]; s32 t[10][16]; } Tab;
typedef struct { s32 x, y; } P;
extern Tab D_800E26EC;
extern P D_800FD9C0[][2];
extern s32 D_800FDA40[];
s32 race_time_to_hundredths(s32);
s32 race_get_final_split_number(void);

s32 ai_set_rival_slowdown(s32 arg0, s32 arg1) {
    s32 k, t, i, d, n, q, m;
    P *p;

    k = race_get_final_split_number();
    t = race_time_to_hundredths(D_800E26EC.t[k][D_800E26EC.b[k][D_800E26EC.a[k][arg1]]]);
    for (i = 0; i < 2; i++) {
        n = D_800FDA40[i];
        d = (t - n < 0) ? 0 : t - n;
        p = (P *)((arg0 * 16 + i * 8) + (s32)D_800FD9C0);
        q = d / 4;
        p->y = q;
        m = n / 4;
        if (q != 0) {
            p->x = m / q;
            if (p->x < 10) {
                p->x = 10;
            }
        }
    }
    return 0;
}
