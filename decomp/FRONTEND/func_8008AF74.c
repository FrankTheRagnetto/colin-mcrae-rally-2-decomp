/* menu_pick_time_trial_gearbox - Stores automatic or manual gears for the arcade time trial, then goes on to the track list, or to the driver page if someone still has to choose. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x1B]; u8 unk1B; } Obj;
extern u8 D_8009B588;
s32 race_get_player_count(void);
void menu_request_page(void *);
void *menu_get_driver_select_page(void);
void *menu_get_arcade_trial_track_page(void);
void save_set_player_auto_gears(u8, u8);

void menu_pick_time_trial_gearbox(Obj *arg0) {
    s32 n;
    void *p;

    n = race_get_player_count() - 1;
    save_set_player_auto_gears(n - D_8009B588, arg0->unk1B);
    if (D_8009B588 == 0) {
        p = menu_get_arcade_trial_track_page();
    } else {
        p = menu_get_driver_select_page();
    }
    menu_request_page(p);
}
