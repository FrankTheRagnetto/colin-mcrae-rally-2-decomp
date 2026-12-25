/* gfx_move_glow - Moves a glowing lamp and turns it the way it faces; either part can be left unchanged. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { s32 f; V a; V b; } O;

void gfx_move_glow(O *o, V *a, V *b) {
    if (o != NULL) {
        if (a != NULL) o->a = *a;
        if (b != NULL) o->b = *b;
    }
}
