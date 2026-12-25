/* gfx_update_scene_tree - Before drawing, goes through the scene and its attached parts, updates positions and marks what this view should draw, leaving out things on track squares out of sight. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct O { s32 f0; struct O *next; struct O *child; s32 fC; u8 p[0x9C]; s16 fAC; u8 q[6]; u8 fB4; u8 fB5; u8 r[2]; u8 fB8; u8 fB9; u16 fBA; } O;
void gfx_update_node_position(O *);

static inline u8 chk(O *o) {
    if (o->fAC < 0 || (o->fBA & 0x20)) return 1;
    return trk_is_square_visible(o->fAC);
}

void gfx_update_scene_tree(O *o, s32 n, u8 on) {
    u8 m; 
    if (o != NULL) {
        m = 1 << n;
        o->fB8 &= ~m;
        if (on ? (o->fBA & 0x10) : (o->fB5 & m)) {
            if (o->fC != 0) {
                gfx_update_node_position(o);
            }
            if (on || chk(o)) {
                o->fB8 |= m;
                for (o = o->child; o != NULL; o = o->next) {
                    gfx_update_scene_tree(o, n, on);
                }
            }
            if (o->fB4 != 2) {
                o->fBA &= ~1;
            }
        }
        o->fBA &= ~0x10;
    }
}

