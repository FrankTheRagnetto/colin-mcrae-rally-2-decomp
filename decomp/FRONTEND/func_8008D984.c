/* menu_update_main_animation - Moves the main menu animation: the line of letters flows and melts into a new shape when another row is selected, one dot runs steadily and six others change speed at random as if racing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y; } Pt;
typedef struct { u8 pad0[8]; s16 id; u8 padA[10]; } Item;
typedef struct { u8 pad0[7]; s8 cur; u8 pad8[8]; Item items[1]; } Menu;
extern s32 D_80098878;
extern Pt D_8009887C[];
extern Pt D_80098914[][19];
extern s32 D_800A3D7C;
extern s32 D_800A3D8C;
extern s32 D_800A3D90;
extern s32 D_800A3D94;
extern s32 D_800A3D9C[];
extern s32 D_800A3DDC[6][10];
extern s32 D_800A3ECC[];
extern Pt D_800A3EEC[];
extern Pt *D_800A3F84;
extern s32 D_800A3F8C[];
void pad_get_state(s32);
s32 menu_get_clock(void);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);
u8 save_is_secret_name_active(s32);
Menu *menu_get_main_page(void);
s32 menu_get_main_choice_change_time(void);
s32 menu_get_main_choice_before(void);
s32 rand(void);

static inline s32 Elapsed(void) {
    s32 r;

    if (D_80098878 == -1) {
        r = 0x140000;
    } else {
        r = (menu_get_clock() - D_80098878) * 0xA0000;
    }
    return r;
}

#define WRAP(x, st) x -= st; if (x < 0) { x = x - (((x + 0xFFFF) >> 16) << 16) + 0x10000; } else if (x > 0) { x = x - ((x >> 16) << 16); }

static inline s32 Ticks(void) {
    if (D_80098878 == -1) {
        return math_div_fixed(0x140000, 0x3E80000);
    } else {
        return math_div_fixed((menu_get_clock() - D_80098878) * 0xA0000, 0x3E80000);
    }
}

static inline void Step(s32 *out, s32 rate) {
    if (D_80098878 == -1) {
        *out = math_mul_fixed(rate, math_div_fixed(0x140000, 0x3E80000));
    } else {
        *out = math_mul_fixed(rate, math_div_fixed((menu_get_clock() - D_80098878) * 0xA0000, 0x3E80000));
    }
}

void menu_update_main_animation(void) {
    s32 step;
    s32 i;
    s32 j;
    u32 t;
    s32 k;
    s32 d;

    pad_get_state(0);
    Step(&step, 0xCCC);
    for (i = 0; i < 200; i++) {
        WRAP(D_800A3F8C[i], step)
    }
    if (save_is_secret_name_active(14)) {
        D_800A3F84 = D_8009887C;
    } else {
        switch (D_800A3D7C) {
        case 0:
            D_800A3D7C = 1;
            D_800A3F84 = D_80098914[D_800A3D8C];
            break;
        case 1:
            switch (menu_get_main_page()->items[menu_get_main_page()->cur].id) {
            case 0:
                D_800A3D8C = 0;
                break;
            case 1:
                D_800A3D8C = 1;
                break;
            case 2:
                D_800A3D8C = 2;
                break;
            case 5:
                D_800A3D8C = 6;
                break;
            case 4:
                D_800A3D8C = D_800A3D94 + 3;
                D_800A3D94 = (u32)(menu_get_clock() - menu_get_main_choice_change_time()) / 50 % 3;
                break;
            }
            if (menu_get_main_choice_before() == -1) {
                D_800A3D90 = D_800A3D8C;
            } else if (menu_get_main_page()->items[menu_get_main_page()->cur].id == 4 && (u32)(menu_get_clock() - menu_get_main_choice_change_time()) >= 26) {
                D_800A3D90 = (u32)(menu_get_clock() - menu_get_main_choice_change_time()) / 50 % 3 + 2;
                if (D_800A3D90 < 3) {
                    D_800A3D90 = 5;
                }
            } else {
                switch (menu_get_main_page()->items[menu_get_main_choice_before()].id) {
                case 0:
                    D_800A3D90 = 0;
                    break;
                case 1:
                    D_800A3D90 = 1;
                    break;
                case 2:
                    D_800A3D90 = 2;
                    break;
                case 5:
                    D_800A3D90 = 6;
                    break;
                case 4:
                    D_800A3D90 = D_800A3D94 + 3;
                    break;
                }
            }
            if (menu_get_main_page()->items[menu_get_main_page()->cur].id == 4) {
                t = (u32)(menu_get_clock() - menu_get_main_choice_change_time()) % 50;
            } else {
                t = menu_get_clock() - menu_get_main_choice_change_time();
            }
            if (t >= 26) {
                D_800A3F84 = D_80098914[D_800A3D8C];
            } else {
                k = math_div_fixed(t << 16, 0x190000);
                for (i = 0; i < 19; i++) {
                    s32 dx = D_80098914[D_800A3D8C][i].x - D_80098914[D_800A3D90][i].x;
                    s32 dy = D_80098914[D_800A3D8C][i].y - D_80098914[D_800A3D90][i].y;

                    D_800A3EEC[i].x = D_80098914[D_800A3D90][i].x + (math_mul_fixed(dx << 16, k) >> 16);
                    D_800A3EEC[i].y = D_80098914[D_800A3D90][i].y + (math_mul_fixed(dy << 16, k) >> 16);
                }
                D_800A3F84 = D_800A3EEC;
            }
            break;
        }
    }
    Step(&step, 0x1333);
    WRAP(D_800A3D9C[0], step)
    i = 14;
    while (i > 0) {
        D_800A3D9C[i] = D_800A3D9C[i - 1];
        i--;
    }
    for (i = 0; i < 6; i++) {
        D_800A3ECC[i] += math_div_fixed((rand() % 101 - 50) << 16, 0x3E80000);
        if (D_800A3ECC[i] > 0x18000) {
            D_800A3ECC[i] = 0x18000;
        }
        if (D_800A3ECC[i] < 0x8000) {
            D_800A3ECC[i] = 0x8000;
        }
    }
    Step(&step, 0x3333);
    for (i = 0; i < 6; i++) {
        WRAP(D_800A3DDC[i][0], math_mul_fixed(step, D_800A3ECC[i]))
        j = 9;
        while (j > 0) {
            D_800A3DDC[i][j] = D_800A3DDC[i][j - 1];
            j--;
        }
    }
    D_80098878 = menu_get_clock();
}
