/* gfx_count_model_textures - Counts the textures a model uses by finding the highest texture number on its three-sided faces, over all the versions of the model. (a best reading, not sure) */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 pad0[6]; u8 unk6; u8 pad7[5]; } Item;
typedef struct { u16 unk0; u16 count; u8 *base; s32 pad8[2]; } Group;
typedef struct { u8 pad0[0x18]; Group groups[3]; u8 pad48; u8 count; } Obj;
s32 gfx_count_model_textures(Obj *arg0) {
    s32 i;
    s32 j;
    s32 max;
    Group *g;
    Item *p;

    max = 0;
    for (i = 0; i < arg0->count; i++) {
        g = &arg0->groups[i];
        p = (Item *)(g->base + g->unk0 * 16);
        for (j = 0; j < g->count; j++, p++) {
            if (max < p->unk6) {
                max = p->unk6;
            }
        }
    }
    return max + 1;
}
