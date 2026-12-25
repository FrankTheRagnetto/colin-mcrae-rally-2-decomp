/* race_get_rally_stage_count - Tells how many stages a rally has: 4, 8 or 10 depending on difficulty, plus one special stage in every second rally. */
typedef int s32; typedef unsigned char u8;

s32 race_get_rally_stage_count(s32 arg0, u8 arg1) {
    switch (arg1) {
    case 0:
        if (arg0 & 1) {
            return 5;
        }
        return 4;
    default:
        if (arg0 & 1) {
            return 0xB;
        }
        return 0xA;
    case 1:
        if (arg0 & 1) {
            return 9;
        }
        return 8;
    }
}
