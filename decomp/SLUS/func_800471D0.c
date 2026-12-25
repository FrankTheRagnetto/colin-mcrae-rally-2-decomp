/* menu_close_page - Runs the closing routine of a page from outside, as a normal exit rather than a step back. */
typedef int s32;
typedef struct Obj { s32 unk0[0x70]; void (*unk1C0)(struct Obj *, s32); } Obj;
void menu_close_page(Obj *arg0) {
    if (arg0->unk1C0 != 0) {
        arg0->unk1C0(arg0, 0);
    }
}
