/* race_count_stages_until_service - Tells how many stages the service screen covers: two normally, only one for the special stage, time trial and one rally mode. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
u8 track_get_stage(void);
u8 race_get_game_mode(void);

s32 race_count_stages_until_service(void) {
    s32 r;

    if (track_get_stage() == 10 || race_get_game_mode() == 2 || race_get_game_mode() == 3) {
        r = 1;
    } else {
        r = 2;
    }
    return r;
}
