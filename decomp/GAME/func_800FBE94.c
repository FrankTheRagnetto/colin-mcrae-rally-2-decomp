/* race_get_knockout_match_driver - Gives the first or second driver of the knockout match being played now. */
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 5; u32 b : 5; u32 c : 22; s32 unk4; s32 unk8; } Item;
typedef struct {
    u32 lo : 3; u32 type : 3; u32 mid : 6; u32 idx : 4; u32 hi : 16;
    Item one[1];
    Item c[2];
    Item b[4];
    Item a[1];
} Head;
Head *race_get_knockout_bracket(void);

s32 race_get_knockout_match_driver(s32 arg0) {
    Head *h;
    Item *p;

    h = race_get_knockout_bracket();
    switch (h->type) {
    case 1:
        p = &h->a[h->idx];
        break;
    case 2:
        p = &h->b[h->idx];
        break;
    case 3:
        p = &h->c[h->idx];
        break;
    case 4:
        p = h->one;
        break;
    }
    return arg0 ? p->b : p->a;
}
