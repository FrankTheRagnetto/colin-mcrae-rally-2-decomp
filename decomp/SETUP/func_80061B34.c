/* menu_is_original_setup_value - Tells whether a value is the one the car arrived with for a given set-up item, so choosing it again can be treated as an undo. */
typedef signed char s8; typedef int s32;
typedef struct { s8 a, b, c[5]; } Opt;
extern Opt D_80078C74[];

s32 menu_is_original_setup_value(s32 i, s32 k, s32 v) {
    switch (k) {
    case 0: return D_80078C74[i].a == v;
    case 1: return D_80078C74[i].b == v;
    case 6: return D_80078C74[i].c[4] == v * 10;
    case 2: return D_80078C74[i].c[0] == v * 10;
    case 3: return D_80078C74[i].c[1] == v * 10;
    case 4: return D_80078C74[i].c[2] == v * 10;
    case 5: return D_80078C74[i].c[3] == v * 10;
    }
    return 0;
}
