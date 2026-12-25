/* SpuIsTransferCompleted - Sony library function (LIBSPU). */
typedef int s32;
extern s32 D_8004A100;
extern s32 D_8004A108;
extern s32 D_8004B764;
s32 TestEvent();

s32 SpuIsTransferCompleted(s32 arg0) {
    s32 r;

    if (D_8004A108 == 1 || D_8004B764 == 1) {
        return 1;
    }
    r = TestEvent(D_8004A100);
    if (arg0 == 1) {
        while (r == 0) {
            r = TestEvent(D_8004A100);
        }
        D_8004B764 = 1;
        return 1;
    }
    if (r == 1) {
        D_8004B764 = r;
    }
    return r;
}
