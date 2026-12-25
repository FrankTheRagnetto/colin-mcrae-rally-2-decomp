/* text_to_lowercase - Turns the capital letters of a text into small ones, in place. */
typedef signed char s8;

s8 *text_to_lowercase(s8 *arg0) {
    s8 *p;
    s8 c;

    if (arg0 != 0) {
        for (p = arg0; (c = *p) != 0; p++) {
            if (c >= 65 && c <= 90) {
                *p = c + 0x20;
            }
        }
    }
    return arg0;
}
