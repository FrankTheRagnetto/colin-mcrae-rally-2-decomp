/* menu_is_slide_running - Tells whether a slide or fade started by this screen is still going; answers no if another one has taken its slot. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 unk0; u32 unk4; u8 pad8[0xC]; u8 unk14; u8 pad15[0xB]; u8 *unk20; s32 unk24; u32 unk28; } Ch;
extern Ch D_8004C4C4[];

s32 menu_is_slide_running(u8 *arg0) {
    Ch *c = &D_8004C4C4[*arg0];
    s32 ret;

    if (c->unk20 != arg0) {
        ret = 0;
    } else {
        if (c->unk14 == 0) {
            ret = c->unk28 < c->unk4;
        } else {
            ret = c->unk28 < c->unk4 + 3;
        }
    }
    return ret;
}
