/* trk_get_object_position - Gives the true position of a knock-down object, even if it has been hidden after being hit. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 k; V3 pos; } Node;
typedef struct { Node *node; s32 b; } Ref;
extern s32 D_800DEAC4;
extern u8 *D_800DEADC;
extern Ref *D_800DEAE4;
extern u8 *D_800DEAFC;
u8 race_get_view_count(void);

void trk_get_object_position(V3 *arg0, Ref **arg1) {
    s32 i;
    s32 j;
    u8 on;

    *arg0 = (*arg1)->node->pos;
    i = (u32)*arg1 - (u32)D_800DEAE4;
    j = (u32)i >> 3;
    i = j;
    if (i < D_800DEAC4 && i >= 0) {
        if (race_get_view_count() >= 2) {
            on = D_800DEAFC[i];
        } else {
            on = D_800DEADC[i] & 1;
        }
        if (!on) {
            arg0->y += 0x3E80000;
        }
    }
}
