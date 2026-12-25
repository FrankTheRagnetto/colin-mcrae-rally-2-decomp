/* text_get_text_height - Works out how tall a piece of text will be on screen, counting its lines. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { s32 pad0[2]; s32 unk8; s32 padC[2]; s32 unk14; } Font;
typedef struct { Font *font; u8 pad[0x10]; u8 used; u8 pad15[3]; } Slot;
extern Slot *D_80049240;

s32 text_get_text_height(u8 arg0, s8 *arg1) {
    s32 n = 1;
    s32 h = 0;
    s8 *p = arg1;
    s32 t;
    Font *f;

    if (D_80049240[arg0].used != 0) {
        while (*p != 0) {
            if (*p == '\n' || *p == '^') {
                n++;
            }
            p++;
        }
        f = D_80049240[arg0].font;
        h = f->unk8 * n;
        t = f->unk14 - 1;
        h += t + n;
    }
    return h;
}
