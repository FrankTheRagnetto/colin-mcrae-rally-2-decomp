/* menu_limit_day_to_month - On the driver's date page, sets how many days the chosen month has, leap years included, and pulls the day back if it no longer exists in that month. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 pad0[0x1B]; u8 year; u8 pad1C[0x13]; u8 month; u8 pad30[0x12]; u8 days; u8 day; } Date;

void menu_limit_day_to_month(Date *arg0) {
    s32 n;
    s32 year;
    s32 day;

    year = arg0->year;
    year += 0x73A;
    day = arg0->day + 1;
    switch (arg0->month) {
    case 3:
    case 5:
    case 8:
    case 10:
        arg0->days = 0x1E;
        n = 0x1E;
        break;
    case 1:
        if (!(year & 3)) {
            arg0->days = 0x1D;
            n = 0x1D;
        } else {
            arg0->days = 0x1C;
            n = 0x1C;
        }
        break;
    case 0:
    case 2:
    case 4:
    case 6:
    case 7:
    case 9:
    case 11:
        arg0->days = 0x1F;
        n = 0x1F;
        break;
    }
    if (n < day) {
        arg0->day = n - 1;
    }
}
