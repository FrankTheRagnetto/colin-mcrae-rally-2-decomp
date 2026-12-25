/* ai_choose_rival_cars - Chooses the car models of the arcade rivals: two drive the player's car and the others get two different models drawn from the same class; the self-playing demo uses fixed cars. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8; typedef signed char s8;
typedef struct { s32 a, b, c; } Sel;
extern Sel D_8004FE0C[2];
extern u32 D_8009A7D0;
extern s32 D_8009A7D4;
extern s8 D_8009A7D8;
extern s32 D_8009A7DC;
u8 race_get_rival_count(void);
u8 race_get_player_car(s32);
s32 car_get_base_model(s32);
u8 sys_is_attract_demo(void);
s32 race_pick_rival_car(s32, s32);
s32 race_pick_special_rival_car(s32, s32);

void ai_choose_rival_cars(void) {
    if (race_get_rival_count()) {
        D_8009A7D0 = car_get_base_model(race_get_player_car(0));
        D_8009A7D4 = race_get_player_car(0);
        if (D_8009A7D0 < 6 || D_8009A7D0 == 0xC) {
            if (sys_is_attract_demo()) {
                D_8004FE0C[0].a = 0;
                D_8004FE0C[1].a = 0;
                D_8004FE0C[0].b = 8;
                D_8004FE0C[1].b = 8;
                D_8004FE0C[0].c = 0xA;
                D_8004FE0C[1].c = 0xA;
            } else {
                D_8009A7D8 = 0;
                D_8004FE0C[0].a = D_8009A7D4;
                D_8004FE0C[1].a = D_8009A7D4;
                D_8009A7DC = race_pick_rival_car(D_8009A7D4, -1);
                D_8004FE0C[0].b = D_8009A7DC;
                D_8004FE0C[1].b = D_8009A7DC;
                D_8009A7DC = race_pick_rival_car(D_8009A7D4, D_8009A7DC);
                D_8004FE0C[0].c = D_8009A7DC;
                D_8004FE0C[1].c = D_8009A7DC;
            }
        } else if (D_8009A7D0 == 8) {
            s32 v = 0x10;

            D_8004FE0C[0].a = v;
            D_8004FE0C[1].a = v;
            D_8004FE0C[0].b = v;
            D_8004FE0C[1].b = v;
            D_8004FE0C[0].c = v;
            D_8004FE0C[1].c = v;
        } else {
            D_8004FE0C[0].a = D_8009A7D4;
            D_8004FE0C[1].a = D_8009A7D4;
            D_8009A7DC = race_pick_special_rival_car(D_8009A7D4, -1);
            D_8004FE0C[0].b = D_8009A7DC;
            D_8004FE0C[1].b = D_8009A7DC;
            D_8009A7DC = race_pick_special_rival_car(D_8009A7D4, D_8009A7DC);
            D_8004FE0C[0].c = D_8009A7DC;
            D_8004FE0C[1].c = D_8009A7DC;
        }
    }
}
