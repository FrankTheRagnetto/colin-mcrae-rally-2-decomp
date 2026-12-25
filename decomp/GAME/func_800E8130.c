/* ai_load_net_inputs - Copies the measurements a neural network asks for (speed, angles, distance from the middle of the road) into its input slots. */
typedef signed char s8; typedef int s32;
void exit(s32) __attribute__((noreturn));

void ai_load_net_inputs(s8 *arg0, s32 *arg1, s32 *arg2) {
    s32 i;

    for (i = 1; i <= arg0[12]; i++) {
        switch (arg0[i]) {
        case 0: arg2[i] = arg1[6]; break;
        case 1: arg2[i] = arg1[7]; break;
        case 3: arg2[i] = arg1[3]; break;
        case 6: arg2[i] = arg1[0]; break;
        case 8: arg2[i] = arg1[13]; break;
        case 9: arg2[i] = arg1[14]; break;
        case 10: arg2[i] = arg1[1]; break;
        case 11: arg2[i] = arg1[2]; break;
        case 12: arg2[i] = arg1[24]; break;
        case 14: arg2[i] = arg1[25]; break;
        case 18: arg2[i] = arg1[30]; break;
        case 20: arg2[i] = arg1[32]; break;
        default: exit(0);
        }
    }
}
