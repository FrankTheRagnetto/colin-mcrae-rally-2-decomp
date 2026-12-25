/* text_get_line_height - Tells how tall one line of a given font is, or zero if that font is not loaded. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 unk0; s32 unk4; s32 unk8; } Obj;
typedef struct { Obj *obj; u8 pad4[0x10]; u8 used; } Slot;
extern Slot *D_80049240;

s32 text_get_line_height(u8 arg0) {
    if (D_80049240[arg0].used) {
        return D_80049240[arg0].obj->unk8;
    }
    return 0;
}
