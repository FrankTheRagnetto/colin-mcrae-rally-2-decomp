/* _spu_Fw1ts - Sony library function (LIBSPU). */
void _spu_Fw1ts(void) {
    volatile int i;
    volatile int v = 13;

    for (i = 0; i < 60; i += 1) {
        v *= 13;
    }
}
