/* menu_open_knockout_gearbox - Opens the automatic or manual gears page of the knock-out challenge, showing the setting the driver being signed in already has. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x1B]; u8 unk1B; } Obj;
extern u8 D_8009B588;
s32 race_get_player_count(void);
u8 race_get_player_gearbox(u8);

void menu_open_knockout_gearbox(Obj *arg0) {
    s32 n;

    n = race_get_player_count() - 1;
    if (race_get_player_gearbox(n - D_8009B588)) {
        arg0->unk1B = 1;
    } else {
        arg0->unk1B = 0;
    }
}
