/* ai_compute_rival_drive_force - Turns the engine's pull into turning force at a rival's wheels: engine damage, losses at high revs, the gear, and the split between front and rear. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct {
    u8 pad0[0x734]; s32 unk734; s32 unk738; u8 pad73C[0x14]; s32 unk750; s32 unk754; s32 unk758; u8 pad75C[0xC];
    s32 unk768; s32 unk76C; s32 unk770[37]; s32 unk804; s32 unk808; s32 unk80C; s32 unk810; u8 pad814[0x2AA]; s8 unkABE;
} Car;
typedef struct { u8 pad0[0x404]; s32 unk404; } Par;
extern Car *D_800DB1CC;
extern Par *D_800DB1D0;
s32 math_mul_fixed(s32, s32);

void ai_compute_rival_drive_force(void) {
    s32 a;
    s32 t;
    s32 b;
    s32 c;

    a = math_mul_fixed(D_800DB1CC->unk750, D_800DB1D0->unk404);
    t = a - math_mul_fixed(D_800DB1CC->unk738, math_mul_fixed(D_800DB1CC->unk758, D_800DB1CC->unk758));
    D_800DB1CC->unk734 = t;
    c = math_mul_fixed(t, D_800DB1CC->unk770[D_800DB1CC->unkABE]);
    b = math_mul_fixed(c, D_800DB1CC->unk768) / 2;
    D_800DB1CC->unk804 = b;
    D_800DB1CC->unk808 = b;
    b = c / 2 - b;
    D_800DB1CC->unk80C = b;
    D_800DB1CC->unk810 = b;
}
