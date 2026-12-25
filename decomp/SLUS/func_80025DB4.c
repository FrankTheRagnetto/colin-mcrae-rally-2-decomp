/* text_format - Fills the gaps of a sentence with numbers or words and gives back the finished text, kept in one shared place until the next use. */
typedef signed char s8; typedef int s32;
extern s8 D_800549F4[];
s8 *strchr(s8 *, s32);
void sprintf();
#define VA(ap, T) (((ap) += 4), *(T *)((ap) - 4))

s8 *text_format(s8 *arg0, ...) {
    s32 a[10];
    s32 i;
    s8 *p = arg0;
    s8 *ap = (s8 *)&arg0 + 4;

    for (i = 0; i < 10; i++) {
        p = strchr(p, '%');
        if (p == 0)
            break;
        p++;
        switch (*p) {
        case 'c':
            a[i] = VA(ap, s8);
            break;
        case 'd':
        case 's':
        default:
            a[i] = VA(ap, s32);
            break;
        }
    }
    sprintf(D_800549F4, arg0, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]);
    return D_800549F4;
}
