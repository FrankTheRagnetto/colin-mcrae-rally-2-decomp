/* menu_measure_all_rows - Measures again the width of every row of up to twelve menus; done after the language changes, because the words have a new length. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 a; s16 id; u8 pad[14]; } I;
typedef struct { u8 pad[6]; s8 n; u8 pad2[9]; I item[1]; } P;
typedef struct { s32 unk0, unk4, unk8; s32 w[21]; s32 unk60, unk64, unk68, unk6C; P *p; } M;
typedef struct { s16 a, b, w; } G;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern M D_8009AF90[12];
void text_to_lowercase(u8 *);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
s32 text_measure_width(s32, u8 *);

void menu_measure_all_rows(void) {
    s32 i, j;

    for (i = 0; i < 12; i++) {
        D_8009AF90[i].unk60 = D_80049A00->w * 24 / 640;
        D_8009AF90[i].unk0 = 0;
        D_8009AF90[i].unk4 = 0;
        if (D_8009AF90[i].p != 0) {
            D_8009AF90[i].unk8 = D_8009AF90[i].p->n;
            for (j = 0; j < D_8009AF90[i].p->n; j++) {
                strcpy(D_80054B6C, text_get_string(D_8009AF90[i].p->item[j].id));
                text_to_lowercase(D_80054B6C);
                D_8009AF90[i].w[j] = text_measure_width(2, D_80054B6C);
            }
        }
    }
}
