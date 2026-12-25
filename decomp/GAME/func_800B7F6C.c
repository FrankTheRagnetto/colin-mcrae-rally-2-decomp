/* replay_pack_controls - Squeezes the driver's controls of one tick (steering, throttle, brake, gear change, handbrake) into four bytes and counts how many ticks they have been held. */
typedef unsigned char u8; typedef int s32;
typedef struct {
    u8 a0 : 1, a1 : 1, a2 : 6;
    u8 b0 : 2, b2 : 6;
    u8 c0 : 6, c6 : 1, c7 : 1;
    u8 d0 : 6, d6 : 1, d7 : 1;
} Pack;

void replay_pack_controls(u8 *arg0, Pack *arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    arg1->d7 = arg3 && arg2;
    arg1->a0 = arg4 && arg2;
    arg1->a1 = arg5 && arg2;
    if (arg0[0] != 0) {
        arg1->d6 = 1;
        arg1->d0 = arg0[0];
    } else {
        arg1->d6 = 0;
        arg1->d0 = arg0[1];
    }
    arg1->a2 = arg0[2];
    arg1->b2 = arg0[3];
    arg1->c7 = arg0[5];
    arg1->b0 = arg0[4] + 1;
    arg1->c6 = arg0[6];
    arg1->c0++;
}
