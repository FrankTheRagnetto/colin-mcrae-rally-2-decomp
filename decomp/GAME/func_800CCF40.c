/* race_store_split_time - Enters the current race time into the standings of the checkpoint the driver has just reached; not used in challenge mode. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
u8 race_get_game_mode(void);
s32 race_get_clock(void);
s32 race_get_split_number(s32);
void race_insert_split_time(s32, s32, s32);

void race_store_split_time(s32 arg0, s32 arg1) {
    s32 temp;

    temp = race_get_split_number(arg0);
    if (race_get_game_mode() != 4) {
        race_insert_split_time(arg1, race_get_clock(), temp);
    }
}
