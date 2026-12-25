/* race_is_human_left_in_knockout - Tells whether any human player is still in the knockout tournament this round, either with a match to play or with a match already won. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 5; u32 b : 5; u32 c : 1; u32 rest : 21; s32 p4, p8; } Ent;
typedef struct { u32 lo : 3; u32 kind : 3; u32 rest : 26; Ent one[1]; Ent two[2]; Ent four[4]; Ent eight[8]; } Tab;
s8 ai_get_computer_driver(u8);
Tab *race_get_knockout_bracket(void);
u8 race_is_knockout_winner_human(Ent *);

s32 race_is_human_left_in_knockout(void) {
    Ent *e = 0;
    s32 n = 0;
    s32 i;
    Tab *t = race_get_knockout_bracket();

    switch (t->kind) {
    case 1:
        n = 8;
        e = t->eight;
        break;
    case 2:
        n = 4;
        e = t->four;
        break;
    case 3:
        n = 2;
        e = t->two;
        break;
    case 4:
        n = 1;
        e = t->one;
        break;
    }
    i = 0;
    if (n) {
        do {
            if ((ai_get_computer_driver(e->a) == -1 && !e->c) ||
                (ai_get_computer_driver(e->b) == -1 && !e->c) || race_is_knockout_winner_human(e)) return 1;
            i++;
            e++;
        } while (i < n);
    }
    return 0;
}
