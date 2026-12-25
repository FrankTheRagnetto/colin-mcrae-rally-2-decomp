/* func_800434C4 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s8 c[6]; } Name;
extern Name D_80048FAC;

void func_800434C4(s32 arg0, Name *arg1) {
    *arg1 = D_80048FAC;
    arg1->c[2] = arg0 / 16 + '0';
    arg1->c[3] = arg0 % 16 + '0';
}
