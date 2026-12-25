/* race_sort_ranking - Puts a list of competitors in order by their score or time, highest first or lowest first; it can start from a fresh list or from the order already there. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;

void race_sort_ranking(s32 *arg0, s8 *arg1, s32 arg2, s32 arg3, u8 arg4) {
    s32 i, j, k;
    s32 a, b;

    if (arg4) {
        for (k = 0; k < arg3; k++) {
            arg1[k] = k;
        }
    }
    for (i = 0; i < arg3; i++) {
        for (j = i + 1; j < arg3; j++) {
            a = arg1[i];
            b = arg1[j];
            switch (arg2) {
            case 0:
                if (arg0[a] < arg0[b]) {
                    arg1[i] = b;
                    arg1[j] = a;
                }
                break;
            case 1:
                if (arg0[a] > arg0[b]) {
                    arg1[i] = b;
                    arg1[j] = a;
                }
                break;
            }
        }
    }
}
