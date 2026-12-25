/* _padGetActSize - Sony library function (LIBPAD). */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 pad[0xE3]; u8 unkE3; u8 pad2[5]; u8 unkE9; u8 pad3[2]; u16 unkEC; } Obj;

s32 _padGetActSize(Obj *arg0) {
    s32 a;
    s32 b;

    a = ((arg0->unkE3 + 1) >> 1) * 4;
    b = ((arg0->unkE9 * 5 + 3) & 0xFFC) + 4;
    return a + b + arg0->unkEC;
}
