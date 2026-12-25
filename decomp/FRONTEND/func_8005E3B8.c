/* save_read_profile_file - Reads a player's profile from the chosen memory card and reports whether it worked, was missing, or the card was taken out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_80090AAC;
extern s32 D_80090AB0;
extern s32 D_80090AB4;
extern s32 D_80090ABC;
extern s32 D_80090AC4;
extern s32 D_80090AC8;
extern s32 D_80090ACC;
extern u8 D_80090AD0;
extern u8 D_80090AD1;
extern s32 D_80090AD4;
extern s32 D_80090AE4;
extern s32 D_80090AE8;
extern u8 D_80090AF8[];
extern s32 (*D_80090D00)(u8 *);
extern u8 *D_8009A570;
void sprintf(u8 *, u8 *, ...);
u8 *text_get_string(s32);
s32 save_check_file_exists(s32, s32);
s32 save_read_card_data(s32, s32, u8 *, u16, u16);
u8 *sys_alloc_memory(s32);
void sys_copy_memory(s32, u8 *, s32);
void sys_free_memory(u8 *);

static __inline__ void msg(u8 *text, s32 kind, s32 secs) {
    D_80090AD4 = kind;
    D_80090AE4 = secs;
    D_80090AE8 = 0;
    D_8009A570 = D_80090AF8;
    sprintf(D_80090AF8, text, D_80090AB4 + 1, D_80090AB4 + 1);
    if (D_80090AE4 > 0) {
        D_80090AE4 *= 60;
    }
    D_80090AAC = 1;
    D_80090AB0 = 1;
}

void save_read_profile_file(void) {
    s32 r;
    u8 *buf;

    r = save_check_file_exists(D_80090ABC, D_80090AB4);
    buf = sys_alloc_memory((D_80090ACC + 0x7F) & ~0x7F);
    if (r == 1) {
        msg(text_get_string(D_80090AD1 ? 0xF9 : 0xFA), 0x1F, -1);
        return;
    }
    if (r == 5) {
        msg(text_get_string(0x10C), 0x1F, -1);
        return;
    }
    if (r == 4) {
        msg(text_get_string(0x10C), 0x1F, -1);
        return;
    }
    if (r == 0) {
        r = save_read_card_data(D_80090ABC, D_80090AB4, buf, D_80090AC8, D_80090ACC);
    }
    if (r >= 8) goto other;
    if (r >= 2) goto other;
    switch (r) {
    case 0:
        if (D_80090D00 != 0 && (u8)D_80090D00(buf) == 0) {
            msg(text_get_string(0xEF), 0x25, -1);
        } else {
            sys_copy_memory(D_80090AC4, buf, D_80090ACC);
            D_80090AD0 = 1;
            msg(text_get_string(0xF2), 4, 2);
        }
        break;
    case 1:
        msg(text_get_string(D_80090AD1 ? 0xF9 : 0xFA), 0x25, -1);
        break;
    default:
    other:
        msg(text_get_string(0xEF), 0x25, -1);
    }
    sys_free_memory(buf);
}
