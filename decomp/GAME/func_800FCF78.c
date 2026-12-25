/* ai_choose_head_to_head_rivals - Chooses who races against whom in the two-car stages: in a rally championship, usually the nearest free computer driver ahead in the standings; in one other mode the fastest computer drivers in order; in the knockout, the drawn pairs. */
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
typedef struct { s8 a, b; } Pair;
typedef struct { u32 w, x, y; } Match;
typedef struct { u32 flags; Match final[1]; Match semi[2]; Match quarter[4]; Match eighth[8]; } Draw;
extern u8 D_80054B6C[];
extern u8 D_8005BC24[];
extern u8 D_8005BC38[];
extern s8 D_800E26EC[];
extern Pair race_hold_head_to_head_pairs[];
s32 race_get_player_count(void);
s32 race_get_game_mode(void);
s32 ai_get_computer_driver(u8);
void * race_get_knockout_bracket(void);
s32 race_get_rally_driver_at_place(s32);
void puts(s8 *);
s32 race_get_player_setup(void);
s32 race_get_player_competitor_number(s32);
s32 race_get_stage_finisher(s32);
void sprintf();
void ai_set_rival_slowdown(s32, s32);
void race_remove_rival_from_rankings(s32, s32);
#define HUMANS (*(s32 *)D_800E26EC)

void ai_choose_head_to_head_rivals(void)
{
    s32 list[4];
    u8 used[16];
    s32 n, mode;
    s32 i, j, k, slot, left, h;
    s32 c, d;
    u8 ok;

    n = race_get_player_count() & 0xFF;
    mode = race_get_game_mode() & 0xFF;
    switch (mode) {
    case 0:
    case 1:
        if (race_get_player_setup() != 1) {
            k = 0;
            for (i = 0; i < 16; i++) {
                c = race_get_rally_driver_at_place(i);
                if (c >= HUMANS) {
                    slot = 15 - c;
                    race_hold_head_to_head_pairs[slot].a = c;
                    race_hold_head_to_head_pairs[slot].b = 16;
                    list[k++] = slot;
                }
                used[i] = 0;
            }
            h = HUMANS;
            left = n;
            for (i = 15; i >= 0; i--) {
                if (left <= 0) break;
                c = race_get_rally_driver_at_place(i);
                if (c >= HUMANS) {
                    slot = 15 - c;
                    if (race_hold_head_to_head_pairs[slot].b == 16) {
                        k = i;
                        do {
                            k--;
                            d = race_get_rally_driver_at_place(k);
                            ok = 0;
                            if (d < HUMANS) ok = used[d] == 0;
                        } while (!ok);
                        left--;
                        race_hold_head_to_head_pairs[slot].b = d;
                        used[d] = 1;
                    }
                } else {
                    if (h == left) {
                        slot = list[h - 1];
                        left--;
                        race_hold_head_to_head_pairs[slot].b = c;
                        used[c] = 1;
                    }
                    h--;
                }
            }
            for (i = 0; i < n; i++) {
                if (race_hold_head_to_head_pairs[slot].b == 16) {
                    for (j = 15; j >= 0; j--) {
                        if (used[j] == 0) {
                            race_hold_head_to_head_pairs[i].b = j;
                            used[j] = 1;
                        }
                    }
                }
            }
            for (i = 0; i < n; i++) {
                ai_set_rival_slowdown(i, race_hold_head_to_head_pairs[i].b);
                race_remove_rival_from_rankings(i, race_hold_head_to_head_pairs[i].b);
            }
        } else {
            race_hold_head_to_head_pairs[0].a = race_get_player_competitor_number(0);
            race_hold_head_to_head_pairs[0].b = race_get_player_competitor_number(1);
        }
        break;
    case 2:
        if (race_get_player_setup() == 1) {
            race_hold_head_to_head_pairs[0].a = race_get_player_competitor_number(0);
            race_hold_head_to_head_pairs[0].b = race_get_player_competitor_number(1);
        } else {
            for (i = 0; i < n; i++) {
                race_hold_head_to_head_pairs[i].a = race_get_player_competitor_number(i);
                race_hold_head_to_head_pairs[i].b = race_get_stage_finisher(i);
                ai_set_rival_slowdown(i, race_hold_head_to_head_pairs[i].b);
                race_remove_rival_from_rankings(i, race_hold_head_to_head_pairs[i].b);
            }
        }
        break;
    case 4: {
        s32 in[2];
        s32 out[2];
        Draw *draw = race_get_knockout_bracket();
        s32 count = 8;
        s32 num;
        Match *e;
        s32 type;
        u8 cpu, human;

        type = (draw->flags >> 3) & 7;
        switch (type) {
        case 3: count = 2; break;
        case 4: count = 1; break;
        case 2: count = 4; break;
        case 1: break;
        }
        num = 0;
        for (i = 0; i < count; i++) {
            cpu = 0;
            human = 0;
            type = (draw->flags >> 3) & 7;
        switch (type) {
            case 1: e = &draw->eighth[i]; break;
            case 2: e = &draw->quarter[i]; break;
            case 3: e = &draw->semi[i]; break;
            case 4: e = &draw->final[0]; break;
            }
            in[0] = e->w & 0x1F;
            in[1] = (e->w >> 5) & 0x1F;
            for (j = 0; j < 2; j++) {
                if ((s8)ai_get_computer_driver(in[j]) == -1) {
                    out[j] = race_get_player_competitor_number(in[j]);
                    cpu = 1;
                } else {
                    d = out[j] = in[j] - (race_get_player_count() & 0xFF);
                    human = 1;
                }
            }
            if (cpu) {
                sprintf(D_80054B6C, D_8005BC24, i);
                puts(D_80054B6C);
                race_hold_head_to_head_pairs[num].a = out[0];
                race_hold_head_to_head_pairs[num].b = out[1];
                if (human) {
                    sprintf(D_80054B6C, D_8005BC38, i, d);
                    puts(D_80054B6C);
                    ai_set_rival_slowdown(i, d);
                }
                num++;
            }
        }
        break;
    }
    }
}
