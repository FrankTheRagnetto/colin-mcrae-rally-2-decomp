/* save_award_race_unlocks - After a race, gives each player what they have earned: trophies for the top three, new rallies and difficulty levels, bonus cars and bonus cheats; notes what is new so the results screen can announce it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    u32 b0 : 1, b1 : 1, b2 : 2, f4 : 2, f6 : 2, c8 : 4, cC : 4, c10 : 4, c14 : 2, c16 : 10;
    u32 t0 : 5, t5 : 5, tA : 5, tF : 17;
} Save;
extern s32 D_800D6BCC[];
extern s32 D_800DA2F0[];
extern s32 D_800DA300[];
extern s32 D_800DA310[];
s32 race_get_player_count(void);
s32 race_get_game_mode(void);
s32 race_get_difficulty(void);
Save *save_get_unlock_progress(void);
void save_mark_unlocks_changed(void);
s32 save_is_cheat_unlocked(s32);
void save_set_cheat_unlocked(s32, u8);
s32 save_is_car_available(s32, s32, s32);
s32 save_give_car_to_player(s32, s32);
void save_set_championship_trophy(s32, s32);
void save_set_rally_trophy(s32, s32, s32);
void save_set_arcade_trophy(s32, s32, s32);
s32 save_is_player_guest(u8);
s32 race_get_player_car(u8);
s32 save_has_all_silver_trophies(s32);
s32 track_get_rally(void);
s32 track_get_stage(void);
s32 race_get_arcade_level(void);
s32 race_get_arcade_race(void);
s32 race_get_rally_stage_count(s32, u8);
s32 race_get_arcade_place(s32);
s32 race_get_championship_place(s32);
s32 race_get_rally_place(s32);
s32 race_get_player_competitor_number(s32);
s32 race_get_finish_place(s32);
#define M m
#define CAC8 ((u8)race_get_player_count())
#define CAE0 ((u8)race_get_game_mode())
#define CAF8 ((u8)race_get_difficulty())
#define E1C ((u8)track_get_rally())
#define E7C ((u8)track_get_stage())
#define ED8 ((u8)race_get_arcade_level())
#define EE8 ((u8)race_get_arcade_race())
#define F D_800DA2F0[i]
#define G2 D_800DA300[i]
#define H D_800DA310[i]
#define GIVE(n) if (!done && (u8)save_give_car_to_player(i, n)) { F |= 0x80; G2 = n; }
#define OPEN(k) if (!(u8)save_is_cheat_unlocked(k)) { save_set_cheat_unlocked(k, 1); F |= 0x2000; H = k + 1; }

void save_award_race_unlocks(void) {
    s32 i;
    Save *sv;
    s32 m;
    u8 open = 0;

    sv = save_get_unlock_progress();
    for (i = 0; i < CAC8; i++) {
        u8 done;
        s32 who;
        F = 0;
        G2 = 0;
        done = save_is_player_guest(i);
        who = race_get_player_competitor_number(i);
        switch (CAE0) {
        case 0:
        case 1:
            if (CAE0 == 0) {
                if (E1C == 7 && E7C == 10 && race_get_championship_place(who) < 3) {
                    save_set_championship_trophy(i, race_get_championship_place(who));
                }
                if (CAF8 == 1 && E1C == 7 && E7C == 10 && race_get_championship_place(who) == 0 && !sv->b0) {
                    sv->b0 = 1;
                    F |= 1;
                    save_mark_unlocks_changed();
                }
            }
            if ((E7C == (u8)race_get_rally_stage_count(E1C, race_get_difficulty()) - 1 || E7C == 10) && race_get_rally_place(who) < 3) {
                save_set_rally_trophy(i, E1C, race_get_rally_place(who));
            }
            if ((E7C == (u8)race_get_rally_stage_count(E1C, race_get_difficulty()) - 1 || E7C == 10) && race_get_rally_place(who) < 6) {
                switch (CAF8) {
                case 0:
                    if (CAE0 == 0) {
                        if (E1C + 1 == sv->c8 && E1C != 7) {
                            sv->c8++;
                            F |= 2;
                            save_mark_unlocks_changed();
                        }
                        if ((E1C + 1) & 1) {
                            M = 1 << ((E1C + 1) >> 1);
                            if (!(m & sv->t0)) {
                                sv->t0 |= m;
                                F |= 0x10;
                                save_mark_unlocks_changed();
                            }
                        }
                    }
                    break;
                case 1:
                    if (CAE0 == 0) {
                        if (E1C + 1 == sv->cC && E1C != 7) {
                            sv->cC++;
                            if (sv->c8 < sv->cC) sv->c8 = sv->cC;
                            F |= 4;
                            save_mark_unlocks_changed();
                        }
                        if ((E1C + 1) & 1) {
                            M = 1 << ((E1C + 1) >> 1);
                            if (!(m & sv->t5)) {
                                sv->t5 |= m;
                                sv->t0 |= m;
                                F |= 0x20;
                                save_mark_unlocks_changed();
                            }
                        }
                    }
                    if (race_get_rally_place(who) == 0) {
                        if (E1C & 1) {
                            if (!done && (u8)save_give_car_to_player(i, D_800D6BCC[(CAF8 - 1) * 4 + (E1C >> 1)])) {
                                F |= 0x80;
                                G2 = D_800D6BCC[(CAF8 - 1) * 4 + (E1C >> 1)];
                            }
                        } else {
                            open = 1;
                        }
                    }
                    break;
                case 2:
                    if (CAE0 == 0) {
                        if (E1C + 1 == sv->c10 && E1C != 7) {
                            sv->c10++;
                            F |= 8;
                            save_mark_unlocks_changed();
                        }
                        if ((E1C + 1) & 1) {
                            M = 1 << ((E1C + 1) >> 1);
                            if (!(m & sv->tA)) {
                                sv->tA |= m;
                                sv->t5 |= m;
                                sv->t0 |= m;
                                F |= 0x40;
                                save_mark_unlocks_changed();
                            }
                        }
                    }
                    if (race_get_rally_place(who) == 0) {
                        if (E1C & 1) {
                            if (!done && (u8)save_give_car_to_player(i, D_800D6BCC[(CAF8 - 1) * 4 + (E1C >> 1)])) {
                                F |= 0x80;
                                G2 = D_800D6BCC[(CAF8 - 1) * 4 + (E1C >> 1)];
                            }
                        } else {
                            open = 1;
                        }
                    }
                    break;
                }
            }
            break;
        case 5:
            if (EE8 == 2 && race_get_arcade_place(i) < 3) {
                save_set_arcade_trophy(i, ED8, race_get_arcade_place(i));
            }
            if ((u8)race_get_player_car(i) < 12 && EE8 == 2 && race_get_arcade_place(i) == 0) {
                if (ED8 == 0) {
                    switch (CAF8) {
                    case 1:
                        if (sv->f4 == 1) {
                            sv->f4 = 2;
                            F |= 0x100;
                            save_mark_unlocks_changed();
                        }
                        GIVE(5)
                        break;
                    case 2:
                        if (sv->f6 == 1) {
                            sv->f6 = 2;
                            F |= 0x200;
                            save_mark_unlocks_changed();
                        }
                        GIVE(2)
                        break;
                    }
                } else {
                    switch (CAF8) {
                    case 1:
                        if (!sv->b1) {
                            sv->b1 = 1;
                            F |= 0x400;
                            save_mark_unlocks_changed();
                        }
                        if (!(sv->c14 & 1)) {
                            sv->c14 |= 1;
                            F |= 0x800;
                            save_mark_unlocks_changed();
                        }
                        GIVE(6)
                        break;
                    case 2:
                        GIVE(3)
                        if (!(sv->c14 & 2)) {
                            sv->c14 |= 2;
                            F |= 0x1000;
                        }
                        break;
                    }
                }
            }
            break;
        case 6:
            if ((u8)race_get_player_car(i) < 12 && !done && ED8 == 2 && race_get_finish_place(i) == 0) {
                if (EE8 == 0) {
                    if ((u8)save_is_car_available(i, 12, 0) && (u8)save_give_car_to_player(i, 13)) { F |= 0x80; G2 = 13; }
                } else {
                    if ((u8)save_is_car_available(i, 12, 0) && (u8)save_give_car_to_player(i, 14)) { F |= 0x80; G2 = 14; }
                }
            }
            break;
        }
        if (open) {
            if (CAF8 == 1) {
                switch (E1C) {
                case 0: OPEN(0) break;
                case 2: OPEN(2) break;
                case 4: OPEN(4) break;
                case 6: OPEN(6) break;
                }
            }
            if (CAF8 == 2) {
                switch (E1C) {
                case 0: OPEN(1) break;
                case 2: OPEN(3) break;
                case 4: OPEN(5) break;
                case 6: OPEN(7) break;
                }
            }
        }
        if (!done && (u8)save_has_all_silver_trophies(i) && (u8)save_give_car_to_player(i, 1)) {
            F |= 0x80;
            G2 = 1;
        }
    }
    for (i = 0; i < CAC8; i++) {
        if (F & 0x2000) {
            save_mark_unlocks_changed();
            break;
        }
    }
}
