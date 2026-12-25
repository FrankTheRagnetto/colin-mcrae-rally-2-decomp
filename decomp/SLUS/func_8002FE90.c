/* pad_init_all - At start-up, switches on the controller ports and sets all eight possible controllers to vibration ready, motors off and sticks uncalibrated. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x38]; s32 a[4]; s32 b[4]; s32 c[4]; union { s32 w; u8 b[4]; } u; } E;
extern E D_80057EC4[8];
extern u8 D_80058294[];
void pad_start_reading(u8 *, u8 *);
void PadStartCom(void);

void pad_init_all(void) {
    s32 i, j;

    pad_start_reading(D_80058294, D_80058294 + 0x22);
    PadStartCom();
    for (i = 0; i < 8; i++) {
        D_80057EC4[i].u.w |= 0x01000000;
        D_80057EC4[i].u.w &= ~0x02000000;
        D_80057EC4[i].u.w &= ~0x04000000;
        D_80057EC4[i].u.w &= ~0x08000000;
        D_80057EC4[i].u.w &= ~0x10000000;
        D_80057EC4[i].u.w &= ~0x20000000;
        D_80057EC4[i].u.w &= ~0x40000000;
        D_80057EC4[i].u.b[0] = 0;
        D_80057EC4[i].u.b[1] = 0;
        for (j = 0; j < 4; j++) {
            D_80057EC4[i].a[j] = 0;
            D_80057EC4[i].b[j] = 0xFFFF0000;
            D_80057EC4[i].c[j] = 0x10000;
        }
    }
}
