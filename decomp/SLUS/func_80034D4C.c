/* gfx_queue_in_layer - Puts one drawing order in the queue for this picture: on top of everything, behind everything, just over the 3D scene, or at an exact depth. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef u32 Tag;
typedef struct { u8 a[0x70]; Tag ot; u8 b[0x207C - 0x74]; } Buf;
typedef struct { u16 id; u16 n; s32 unk4; Tag *front; Tag *back; u8 a[0x50]; Buf buf[2]; } Scr;
extern Scr *D_80049A00;
void AddPrim();

void gfx_queue_in_layer(u32 arg0, Tag *arg1) {
    Tag *q;
    Tag *p;
    u32 old, t;

    if (arg1 != 0) {
        q = arg1;
        switch (arg0) {
        case 0:
            p = D_80049A00->front;
            D_80049A00->front = q;
            break;
        case 1:
            p = D_80049A00->back;
            D_80049A00->back = q;
            break;
        case 2:
            if (D_80049A00->front == &D_80049A00->buf[D_80049A00->n].ot)
                D_80049A00->front = q;
            AddPrim(&D_80049A00->buf[D_80049A00->n].ot, q);
            return;
        default:
            AddPrim(arg0, arg1);
            return;
        }
        old = *p;
        t = old & 0xFF000000;
        *p = t | ((u32)arg1 & 0xFFFFFF);
        t = *q & 0xFF000000;
        *q = t | (old & 0xFFFFFF);
    }
}
