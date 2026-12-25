/* trk_sort_scenery_into_squares - Hands every scenery object to the track square it stands on. On a split screen only the objects marked as always present are kept, so there is less to draw. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct Node { struct Node *next; u8 unk4[0x10]; union { u32 w; u8 b[4]; } unk14; } Node;
typedef struct { u8 pad0[0xC]; s32 unkC; u8 pad10[0xC]; } Ent;
extern Node *D_80049E30;
extern u8 D_80049E38;
extern Ent *D_8005837C;
s16 trk_get_square_at_point(u8 *);

void trk_sort_scenery_into_squares(void) {
    Node *n;
    s32 i;

    for (n = D_80049E30; n != 0; n = n->next) {
        if ((n->unk14.b[3] & 1) || D_80049E38 != 0) {
            i = trk_get_square_at_point(n->unk4);
            if (i >= 0) {
                Ent *base = D_8005837C;
                Ent *e = (Ent *)(i * sizeof(Ent) + (u32)base);
                n->unk14.w = (n->unk14.w & 0xFF000000) | (e->unkC & 0xFFFFFF);
                e->unkC = (s32)n;
            }
        }
    }
}
