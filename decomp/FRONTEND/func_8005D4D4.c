/* save_list_championships - Writes one line for each of the four places in the championship file: players' names, kind of game, rally and stage, or the empty text if nothing valid is there. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 name[12]; } Name;
typedef struct {
    s32 magic, size, chkA, chkB;
    u32 b0 : 7; u32 kind : 3; u32 n : 4; u32 b14 : 18;
    u8 pad14[0x90];
    Name names[0x8C];
    s32 pad734[2];
    u32 w0 : 8; u32 month : 5; u32 day : 5; u32 w18 : 14;
    u8 pad740[0x10];
    s32 notA, notB;
    u8 pad758[0x28];
} Save;
extern u8 D_80054B6C[];
extern u8 D_8005AE7C[];
extern u8 D_8005AE80[];
extern u8 D_8005AE88[];
extern u8 D_8005AE8C[];
extern u8 D_8005AE94[];
extern u8 D_8005AEA0[];
extern s32 D_80090AAC;
extern Save *D_80090AC4;
extern u8 D_80090D41;
extern u8 D_80090D4C;
extern u8 *D_80090D54[];
extern u8 D_8009A580[4][0x80];
extern Save *D_8009A780[4];
void sprintf();
void sys_free_memory(Save *);
u8 *text_get_string(s32);
void strcat(u8 *, u8 *);

static inline u8 valid(Save *s) {
    if (s->magic == 0x1A2B3C4D && s->size == 0x758 && s->chkA == ~s->notA && s->chkB == ~s->notB) {
        return 1;
    }
    return 0;
}

void save_list_championships(void) {
    s32 i, j;
    Save *s, *q;

    for (i = 0; i < 4; i++) {
        D_8009A780[i] = 0;
        s = &D_80090AC4[i];
        q = s;
        sprintf(D_8009A580[i], text_get_string(0x125));
        if (valid(s)) {
            D_8009A780[i] = q;
            D_8009A580[i][0] = D_8005AE7C[0];
            for (j = 0; j < s->n; j++) {
                sprintf(D_80054B6C, D_8005AE80, s->names[j].name);
                strcat(D_8009A580[i], D_80054B6C);
                if (j < s->n - 1) {
                    strcat(D_8009A580[i], D_8005AE88);
                }
            }
            sprintf(D_80054B6C, D_8005AE8C, text_get_string(s->kind + 0xB9));
            strcat(D_8009A580[i], D_80054B6C);
            if (s->day + 1 == 11) {
                sprintf(D_80054B6C, D_8005AE94, D_80090D54[s->month], text_get_string(0xB8));
            } else {
                sprintf(D_80054B6C, D_8005AEA0, D_80090D54[s->month], s->day + 1);
            }
            strcat(D_8009A580[i], D_80054B6C);
        }
    }
    if (D_80090D41 != 0 && D_80090D4C != 0) {
        sys_free_memory(D_80090AC4);
        D_80090D4C = 0;
    }
    D_80090AAC = 0x2A;
}
