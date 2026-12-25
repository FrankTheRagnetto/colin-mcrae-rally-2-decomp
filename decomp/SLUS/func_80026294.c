/* text_to_uppercase - Turns the small letters of a text into capitals, in place. */
typedef signed char s8;

s8 *text_to_uppercase(s8 *arg0) {
    s8 *p;
    s8 c;

    if (arg0 != 0) {
        for (p = arg0; (c = *p) != 0; p++) {
            if (c >= 97 && c <= 122) {
                *p = c - 0x20;
            }
        }
    }
    return arg0;
}
