/* save_is_card_profile_in_use - Tells whether a profile listed on a memory card is already being used by a player, so it cannot be loaded twice. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s8 name[4]; u32 a : 21, b : 1, c : 6, d : 4; s32 f8; } N;
typedef struct { N n; u8 p[0x64C - 12]; } S;
typedef struct { u32 lo : 18, slot : 4, hi : 10; u8 p[0x2C]; } P;
extern P D_8004E050[];
extern S D_8004E364[];
extern N D_8004FC94[][15];
s32 strcmp(s8 *, s8 *);

s32 save_is_card_profile_in_use(s32 arg0, s32 arg1) {
    N *r = &D_8004FC94[arg0][arg1];
    s32 i;

    for (i = 0; i < 16; i++) {
        s32 k = D_8004E050[i].slot;

        if (k != 15) {
            N *q = &D_8004E364[k].n;
            if (r->a == q->a && r->c == q->c && strcmp(r->name, q->name) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
