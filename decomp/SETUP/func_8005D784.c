/* save_format_card_in_service - Formats the memory card and shows whether it worked, or that there is no card. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef void (*FN)(void);
extern s32 D_80074A58, D_80074A5C, D_80074A60;
extern u8 D_80074A7D;
extern s32 D_80074A80, D_80074A90, D_80074A94;
extern u8 D_80074AA4[];
extern u8 *D_80078534;
void sprintf(u8 *, u8 *, s32, s32);
u8 *text_get_string(s32);
s32 save_format_card_slot(s32);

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

void save_format_card_in_service(s32 arg0, s32 arg1) {
    s32 r = save_format_card_slot(D_80074A60);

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
    start(text_get_string(0x117), arg0, 2);
    return;
one:
    start(text_get_string(D_80074A7D ? 0x10B : 0x10C), arg1, -1);
    return;
mid:
    start(text_get_string(0x118), arg1, -1);
    return;
other:
    start(text_get_string(0x118), arg1, -1);
}
