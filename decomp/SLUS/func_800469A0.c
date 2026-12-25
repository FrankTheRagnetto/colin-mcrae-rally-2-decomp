/* menu_add_grid_line - Adds a row of a grid: left and right pick a cell and the column is kept when the cursor moves up or down. Used for the letters of a name and the grid of saved drivers. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 f0; s16 f4; u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 4; s8 f7; s16 f8; s8 fA, fB; s32 fC; s32 f10; } I;
typedef struct { u8 p[6]; s8 n; u8 q[9]; I it[1]; } M;

static inline void init(I *p) {
    p->f0 = 0;
    p->f4 = -1;
    p->f7 = 0;
    p->f8 = 0;
    p->f10 = 0;
    p->fA = 0;
    p->fB = 0;
    p->fC = 0;
    p->b0 = 1;
    p->b1 = 1;
    p->b2 = 0;
    p->b3 = 0;
}

void menu_add_grid_line(M *arg0, s32 arg1, s16 arg2, s8 arg3, s32 arg4, u8 arg5, s32 arg6, s32 arg7, s32 arg8) {
    I *p = &arg0->it[arg0->n];

    init(p);
    arg0->it[arg0->n].f0 = arg1;
    arg0->it[arg0->n].f4 = arg2;
    arg0->it[arg0->n].f7 = 6;
    arg0->it[arg0->n].fA = arg3;
    arg0->it[arg0->n].fB = arg4;
    arg0->it[arg0->n].b2 = arg5;
    arg0->it[arg0->n].f8 = arg8;
    arg0->it[arg0->n].f10 = arg7;
    arg0->n++;
}
