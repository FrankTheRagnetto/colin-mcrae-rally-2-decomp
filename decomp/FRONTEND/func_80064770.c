/* save_get_arcade_trophy - Tells the best trophy a player has won in one arcade group at one difficulty; the easiest difficulty has only one group. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 18; u32 b : 4; u32 c : 10; u8 p[0x2C]; } P;
typedef struct { u32 a : 6; u32 z : 2; u32 a0 : 2; u32 b0 : 2; u32 a1 : 2; u32 b1 : 2; u32 r : 16; u8 p[0x648]; } Q;
extern P D_8004E050[];
extern Q D_8004E97C[];

s32 save_get_arcade_trophy(s32 arg0, s32 arg1, s32 arg2) {
    P *t = D_8004E050;
    Q *q = &D_8004E97C[((P *)(arg0 * sizeof(P) + (u32)t))->b];

    switch (arg2) {
    case 0:
        return q->z;
    case 1:
        if (arg1 == 0)
            return q->a0;
        return q->a1;
    case 2:
        if (arg1 == 0)
            return q->b0;
        return q->b1;
    }
    return 0;
}
