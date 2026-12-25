/* race_setup_knockout_players - Prepares the next knockout match: two views if both drivers are human, otherwise one, and gives each car its controller or none. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u32 a : 5; u32 b : 5; u32 hi : 22; s32 t0, t1; } Duel;
typedef struct { u32 b0 : 3; u32 mode : 3; u32 b6 : 6; u32 n : 4; u32 hi : 16; Duel fin; Duel semi[2]; Duel quart[4]; Duel first[8]; } Cup;
s8 ai_get_computer_driver(u8);
Cup *race_get_knockout_bracket(void);
void race_set_view_count(s32);
u8 race_get_view_count(void);
void car_set_pad_port(s32, s8);
void race_setup_knockout_players(void) {
    Cup *c = race_get_knockout_bracket();
    u8 both = 1;
    s32 i;
    switch (c->mode) {
    case 1:
        if (ai_get_computer_driver(c->first[c->n].a) != -1 || ai_get_computer_driver(c->first[c->n].b) != -1) both = 0;
        break;
    case 2:
        if (ai_get_computer_driver(c->quart[c->n].a) != -1 || ai_get_computer_driver(c->quart[c->n].b) != -1) both = 0;
        break;
    case 3:
        if (ai_get_computer_driver(c->semi[c->n].a) != -1 || ai_get_computer_driver(c->semi[c->n].b) != -1) both = 0;
        break;
    case 4:
        if (ai_get_computer_driver(c->fin.a) != -1 || ai_get_computer_driver(c->fin.b) != -1) both = 0;
        break;
    }
    race_set_view_count(both ? 2 : 1);
    for (i = 0; i < 2; i++) {
        car_set_pad_port(i, i);
        if (i >= race_get_view_count()) car_set_pad_port(i, -1);
    }
}
