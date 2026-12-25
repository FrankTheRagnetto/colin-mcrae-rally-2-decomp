/* menu_start_slide - Starts a slide or fade from one value to another in a given number of steps, using one of four shared slots; used for scrolling and fading the after-race and knockout screens. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 type; s8 dir; u8 pad2[2]; s32 unk4, unk8, unkC, unk10; u8 unk14; u8 pad15[3]; u8 unk18; u8 pad19[3]; s32 unk1C; u8 *unk20; s32 unk24, unk28; } Fade;
extern Fade D_8004C4C4[];

static __inline__ u8 chk(u8 n) {
    u8 c;
    u8 *p;
    s32 k;
    
    p = (u8 *)&D_8004C4C4[n];
    c = n;
    k = 0x18; do {
        c |= *p++;
    k--; } while (k);
    return c;
}
static __inline__ void chk2(u8 n, Fade *f) {
    u8 c;
    u8 *p;
    s32 k;
    
    p = (u8 *)&D_8004C4C4[n];
    c = n;
    k = 0x18; do {
        c |= *p++;
    k--; } while (k);
    f->unk18 = c;
}

void menu_start_slide(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6) {
    s32 sum = arg2 * (arg2 + 1) / 2;
    s32 i, j, k;
    Fade *f;
    u8 c;
    u8 *p;

    if (*arg0 < 4 && D_8004C4C4[*arg0].unk20 == arg0) {
        D_8004C4C4[*arg0].type = 5;
    }
    i = 0;
    for (j = 0; j < 4; j++) {
        if (D_8004C4C4[i].type == 5) {
            break;
        }
        i = (i + 1) % 4;
    }
    *arg0 = i;
    f = &D_8004C4C4[*arg0];
    switch (arg1) {
    case 0:
        f->unk1C = ((arg5 - arg4) << 12) / arg2;
        f->unk8 = arg4;
        break;
    case 1:
        f->unk1C = ((arg4 - arg5) << 12) / arg2;
        arg2 += 0x11;
        f->unk8 = arg5;
        break;
    case 2:
        f->unk1C = ((arg4 - arg5) << 12) / sum;
        f->unk8 = arg5;
        break;
    case 3:
        f->unk1C = ((arg5 - arg4) << 12) / sum;
        f->unk8 = arg4;
        break;
    case 4:
        f->unk1C = ((arg4 - arg5) << 12) / sum;
        arg2 += 0x11;
        f->unk8 = arg5;
        break;
    case 5:
    default:
        return;
    }
    f->type = arg1;
    f->unk4 = arg2;
    f->dir = f->unk1C < 0 ? -1 : 1;
    f->unk14 = arg6;
    f->unk10 = arg4;
    f->unkC = arg5;
    f->unk24 = arg3;
    f->unk20 = arg0;
    f->unk28 = 0;
    c = *arg0; f->unk18 = chk(c);
}
