/* ai_update_rival_engine_revs - Updates a rival's engine speed: free-revving up to the limiter in neutral, otherwise following how fast the driven wheels turn in the current gear. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct {
    u8 pad0[0x734]; s32 unk734; s32 unk738; u8 pad73C[0xC]; s32 unk748; s32 unk74C; s32 unk750; s32 unk754; s32 unk758;
    u8 pad75C[0xC]; s32 unk768; s32 unk76C; s32 unk770[37]; s32 unk804; s32 unk808; s32 unk80C; s32 unk810;
    s32 unk814; s32 unk818; s32 unk81C; s32 unk820; u8 pad824[0x29A]; s8 unkABE;
} Car;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);

void ai_update_rival_engine_revs(void) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;

    if (D_800DB1CC->unkABE == 0) {
        D_800DB1CC->unk758 += math_mul_fixed(D_800DB1CC->unk734, 0xA0000);
        if (D_800DB1CC->unk758 > D_800DB1CC->unk748) {
            D_800DB1CC->unk758 = D_800DB1CC->unk748;
        }
    } else {
        a = math_mul_fixed(D_800DB1CC->unk814, D_800DB1CC->unk770[D_800DB1CC->unkABE]) + math_mul_fixed(D_800DB1CC->unk818, D_800DB1CC->unk770[D_800DB1CC->unkABE]);
        b = math_mul_fixed(D_800DB1CC->unk81C, D_800DB1CC->unk770[D_800DB1CC->unkABE]) + math_mul_fixed(D_800DB1CC->unk820, D_800DB1CC->unk770[D_800DB1CC->unkABE]);
        c = a / 2;
        d = b / 2;
        e = d + math_mul_fixed(c - d, D_800DB1CC->unk768);
        D_800DB1CC->unk758 += math_mul_fixed(e - D_800DB1CC->unk758, 0x10000);
    }
}
