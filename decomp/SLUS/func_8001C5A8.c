/* save_reset_records - Fills every record table with its starting values: one hour for rally totals, eight minutes for stages, four minutes for super special stages and arcade. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 v; } T;
typedef struct { T t; u32 a : 6, b : 1, c : 7, d : 4, e : 14; s8 f8[4]; } A;
typedef struct { T t; u32 a : 6, b : 1, c : 4, d : 4, e : 17; s32 f8; } B;
typedef struct { T t; u32 a : 6, b : 1, c : 16, d : 9; } C;
typedef struct { T t; u32 a : 6, b : 1, c : 3, d : 6, e : 16; s32 f8; } D;
typedef struct {
    A a[3][5];
    B b[8][3][5];
    C c[8][11];
    s16 cs[8][11][10];
    D d[3][3][5];
    C e[3][3];
    s16 es[3][3][6];
} Rec;
extern T D_800482C4;
#define ST(x) *(&(x)) = D_800482C4
static __inline__ void SetT(T *p) { *p = D_800482C4; }
static __inline__ void SetV(T *p, T v) { *p = v; }
static __inline__ void SetP(T *p, T *v) { *p = *v; }

void save_reset_records(Rec *r) {
    s32 i, j, k;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 5; j++) {
            ST(r->a[i][j].t);
            r->a[i][j].a = 0;
            r->a[i][j].b = 0;
            r->a[i][j].c = 0;
            r->a[i][j].d = 15;
            for (k = 0; k < 3; k++) {
                r->a[i][j].f8[k] = 0;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 5; k++) {
                ST(r->b[i][j][k].t);
                r->b[i][j][k].a = 0;
                r->b[i][j][k].b = 0;
                r->b[i][j][k].f8 = 360000;
                r->b[i][j][k].c = 15;
                r->b[i][j][k].d = 0;
            }
        }
        for (j = 0; j < 11; j++) {
            ST(r->c[i][j].t);
            r->c[i][j].a = 0;
            r->c[i][j].b = 0;
            if (j == 10) {
                r->c[i][j].c = 24000;
            } else {
                r->c[i][j].c = 48000;
            }
        }
        for (j = 0; j < 11; j++) {
            s32 m;
            if (j == 10) {
                for (m = 0; m < 10; m++) {
                    r->cs[i][j][m] = m * 12000;
                }
            } else {
                for (m = 0; m < 10; m++) {
                    r->cs[i][j][m] = m * 6000;
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 5; k++) {
                ST(r->d[i][j][k].t);
                r->d[i][j][k].a = 0;
                r->d[i][j][k].b = 0;
                r->d[i][j][k].c = 5;
                r->d[i][j][k].d = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            ST(r->e[i][j].t);
            r->e[i][j].a = 0;
            r->e[i][j].b = 0;
            r->e[i][j].c = 24000;
            for (k = 0; k < 6; k++) {
                r->es[i][j][k] = k * 6000;
            }
        }
    }
}
