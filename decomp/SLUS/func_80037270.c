/* _padWaitRXready - Sony library function (LIBPAD). */
typedef unsigned short u16;
typedef struct { u16 data, pad2, stat, mode, ctrl; } Sio;
extern volatile Sio *D_80049F8C;

void _padWaitRXready(void) {
    while (!(D_80049F8C->stat & 2)) {
    }
}
