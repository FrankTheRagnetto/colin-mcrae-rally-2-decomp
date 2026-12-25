/* menu_finish_page - Last step of building a page: puts the cursor on the first line that can be chosen, starting from the wanted one. */
typedef signed char s8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 16; u32 used : 1; u32 ready : 1; u32 rest : 14; s32 x4, x8, xC, x10; } Slot;
typedef struct { s32 x0; char x4, x5; s8 n; s8 cur; s32 x8; s8 want; char xD[7]; Slot slot[1]; } List;

void menu_finish_page(List *l) {
    s32 i, k;

    if (l->want >= 0 && l->want < l->n) {
        l->cur = l->want;
    }
    for (i = 0; i < l->n; i++) {
        k = (l->cur + i) % l->n;
        if (l->slot[k].used && l->slot[k].ready) {
            l->cur = k;
            return;
        }
    }
}
