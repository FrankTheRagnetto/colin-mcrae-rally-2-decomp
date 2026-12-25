/* menu_get_line_value - Reads the value now chosen on a line found by its tag, or -1 if there is no such line or it holds no value. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 pad0[7]; s8 type; s16 id; u8 padA; u8 value; u8 padC[8]; } Item;
typedef struct { u8 pad0[6]; s8 count; s8 cur; u8 pad8[8]; Item item[1]; } Menu;

static inline s32 find(Menu *m, s32 id) {
    s32 i;

    for (i = 0; i < m->count; i++) {
        Item *p = &m->item[i];

        if (p->id == id) {
            return i;
        }
    }
    return -1;
}

static inline Item *get(Menu *m, s32 id) {
    s32 i = find(m, id);

    if (i != -1) {
        return &m->item[i];
    }
    return 0;
}

s32 menu_get_line_value(Menu *arg0, s32 arg1) {
    Item *p = get(arg0, arg1);

    if (p == 0) {
        return -1;
    }
    switch (p->type) {
    case 3:
    case 5:
    case 6:
        return p->value;
    }
    return -1;
}
