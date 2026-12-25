/* _spu_note2pitch - Sony library function (LIBSPU). */
typedef unsigned short u16; typedef short s16; typedef int s32; typedef unsigned int u32;
extern u16 D_8004B7D0[];
extern u16 D_8004B7E8[];


u16 _spu_note2pitch(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 pitch; u32 v; s32 note; s16 oct; s16 tone; s16 q;

    arg3 += arg1;
    v = arg3 & 0xFFFF;
    note = (s16)(arg2 + (v >> 7) - arg0);
    arg3 = v;
    arg3 &= 0x7F;
    pitch = (s32)note / 12;
    oct = pitch - 2;
    tone = note % 12;
    if (tone < 0) {
        tone += 12;
        oct = pitch - 3;
        
    }
    pitch = (D_8004B7D0[(s16)tone] * D_8004B7E8[(u16)arg3]) >> 16;
    if (oct >= 0) {
        pitch = 0x3FFF;
    } else { s32 sh = -oct;
        pitch += 1 << (sh - 1);
        pitch >>= sh;
    }
    return pitch;
}
