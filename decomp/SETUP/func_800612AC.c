/* menu_store_repaired_cars - When leaving the service area, saves each player's car condition, repairs included, so the next stage starts with it. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 b[0x12F]; } Rec;
extern Rec D_80078784[];
u8 race_get_player_count(void);
Rec *car_get_carried_state(s32);

void menu_store_repaired_cars(void) {
    s32 i;

    for (i = 0; i < race_get_player_count(); i++) {
        *car_get_carried_state(i) = D_80078784[i];
    }
}
