/* func_80038FA4 -  (a best reading, not sure) */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 pad0[0x46]; u8 unk46; u8 pad47[0x9F]; u16 unkE6; } Obj;

s32 func_80038FA4(Obj *arg0) {
    if (arg0->unkE6 == 0 || arg0->unk46 != 0xFF) {
        return 1;
    }
    return 0;
}
