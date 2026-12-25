/* menu_sum_repair_time - Adds up the time of all the repairs a player has picked; nothing in the game seems to use it. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
extern s32 D_80075CDC[];
extern u8 D_80078C44[][12];

s32 menu_sum_repair_time(s32 arg0) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (D_80078C44[arg0][i] != 0) {
            switch (i) {
            case 1:
                sum += D_80075CDC[1] * 6000;
                break;
            case 2:
                sum += D_80075CDC[2] * 6000;
                break;
            case 3:
                sum += D_80075CDC[3] * 6000;
                break;
            case 4:
                sum += D_80075CDC[4] * 6000;
                break;
            case 5:
                sum += D_80075CDC[5] * 6000;
                break;
            case 6:
                sum += D_80075CDC[6] * 6000;
                break;
            case 7:
                sum += D_80075CDC[7] * 6000;
                break;
            case 8:
                sum += D_80075CDC[8] * 6000;
                break;
            case 9:
                sum += D_80075CDC[9] * 6000;
                break;
            case 10:
                sum += D_80075CDC[10] * 6000;
                break;
            case 11:
                sum += D_80075CDC[11] * 6000;
                break;
            }
        }
    }
    return sum;
}
