/* save_rewrite_existing_file - Writes the saved data back only if its file is already on the memory card; if the card is missing, unformatted or lacks the file, it shows a message and goes back to the card choice. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_80074A58, D_80074A5C, D_80074A60, D_80074A68, D_80074A6C, D_80074A70;
extern u16 D_80074A74, D_80074A78;
extern u8 D_80074A7C, D_80074A7D;
extern s32 D_80074A80, D_80074A90, D_80074A94;
extern u8 D_80074AA4[];
extern u8 *D_80078534;
void sprintf(u8 *, u8 *, s32, s32);
u8 *text_get_string(s32);
s32 save_check_file_exists(s32, s32);
s32 save_write_card_data(s32, s32, s32, s32, s32, s32, s32);

static inline void start(u8 *text, s32 cb, s32 time) {
    D_80074A80 = cb;
    D_80074A90 = time;
    D_80074A94 = 0;
    D_80078534 = D_80074AA4;
    sprintf(D_80074AA4, text, D_80074A60 + 1, D_80074A60 + 1);
    if (D_80074A90 > 0) {
        D_80074A90 *= 60;
    }
    D_80074A58 = 1;
    D_80074A5C = 1;
}

void save_rewrite_existing_file(void) {
    s32 r = save_check_file_exists(D_80074A68, D_80074A60);

    if (r == 1) {
        if (D_80074A7D) {
            start(text_get_string(0x10B), 0x14, -1);
        } else {
            start(text_get_string(0x10C), 0x14, -1);
        }
        return;
    }
    if (r == 5) {
        start(text_get_string(0x11E), 0x14, -1);
        return;
    }
    if (r == 4) {
        start(text_get_string(0x11E), 0x14, -1);
        return;
    }
    if (r == 0) {
        r = save_write_card_data(D_80074A68, D_80074A60, D_80074A70, D_80074A74, D_80074A78, D_80074A6C, 0);
    }
    if (r >= 8) goto other;
    if (r >= 2) goto other;
    switch (r) {
    case 0:
        goto none;
    case 1:
        goto one;
    default:
        goto mid;
    }
none:
    D_80074A7C = 1;
    start(text_get_string(0x11F), 4, 2);
    return;
one:
    start(text_get_string(D_80074A7D ? 0x10B : 0x10C), 0x1C, -1);
    return;
mid:
    start(text_get_string(0x120), 0x1C, -1);
    return;
other:
    start(text_get_string(0x120), 0x1C, -1);
}
