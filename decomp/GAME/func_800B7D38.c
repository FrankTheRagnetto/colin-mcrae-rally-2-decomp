/* race_write_competitor_name - Writes the name of a competitor from the list of drivers, using the player's own name when that competitor is a human. */
typedef int s32; typedef unsigned char u8;
extern u8 D_80054B6C[];
extern u8 D_8005B8D4[];
u8 race_get_player_count(void);
s32 race_get_player_competitor_number(s32);
void *race_get_player_driver_name(u8);
void *race_get_rival_driver_name(s32);
void sprintf(u8 *, u8 *, void *);

void race_write_competitor_name(s32 arg0) {
    s32 i;

    for (i = 0; i < race_get_player_count(); i++) {
        if (arg0 == race_get_player_competitor_number(i)) {
            sprintf(D_80054B6C, D_8005B8D4, race_get_player_driver_name(i));
            return;
        }
    }
    sprintf(D_80054B6C, D_8005B8D4, race_get_rival_driver_name(arg0));
}
