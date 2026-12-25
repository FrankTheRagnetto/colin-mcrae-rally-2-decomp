/* menu_get_button_name - Gives the text to show for the button assigned to an action, with different names for the main buttons when the other kind of controller is plugged in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s8 c[3]; } S3;
typedef struct { s8 c[5]; } S5;
typedef struct { u8 p[0x38]; u16 key[1]; } Map;
extern u8 D_8005ADB4[];
extern u8 D_8005ADB8[];
extern u8 D_8005ADBC[];
extern u8 D_8005ADC0[];
extern u8 D_8005ADC4[];
extern u8 D_8005ADC8[];
extern u8 D_8005ADCC[];
extern u8 D_8005ADD0[];
extern u8 D_8005ADD4[];
extern u8 D_8005ADD8[];
extern u8 D_8005ADDC[];
extern u8 D_8005ADE0[];
extern S3 D_8005ADE4;
extern S3 D_8005ADE8;
extern S3 D_8005ADEC;
extern S3 D_8005ADF0;
extern S3 D_8005ADF4;
extern S5 D_8005ADF8;
extern S5 D_8005AE00;
extern s32 D_80090A84;
extern u8 D_8009A3CC[];
extern Map D_8009A3DC;
u8 *strcpy(u8 *, u8 *);

u8 *menu_get_button_name(s32 arg0) {
    u8 jp = D_80090A84 == 4;

    switch (D_8009A3DC.key[arg0]) {
    case 0x4000:
        strcpy(D_8009A3CC, jp ? D_8005ADB4 : D_8005ADB8);
        break;
    case 0x1000:
        strcpy(D_8009A3CC, jp ? D_8005ADBC : D_8005ADC0);
        break;
    case 0x8000:
        strcpy(D_8009A3CC, jp ? D_8005ADC4 : D_8005ADC8);
        break;
    case 0x2000:
        strcpy(D_8009A3CC, jp ? D_8005ADCC : D_8005ADD0);
        break;
    case 0x400:
        strcpy(D_8009A3CC, jp ? D_8005ADD4 : D_8005ADD8);
        break;
    case 0x800:
        strcpy(D_8009A3CC, jp ? D_8005ADDC : D_8005ADE0);
        break;
    case 0x100:
        *(S3 *)D_8009A3CC = D_8005ADE4;
        break;
    case 0x200:
        *(S3 *)D_8009A3CC = D_8005ADE8;
        break;
    case 2:
        *(S3 *)D_8009A3CC = D_8005ADEC;
        break;
    case 4:
        *(S3 *)D_8009A3CC = D_8005ADF0;
        break;
    case 0x10:
        *(S3 *)D_8009A3CC = D_8005ADF4;
        break;
    case 0x40:
        *(S5 *)D_8009A3CC = D_8005ADF8;
        break;
    default:
        *(S5 *)D_8009A3CC = D_8005AE00;
        break;
    }
    return D_8009A3CC;
}
