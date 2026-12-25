/* cd_fix_file_name - Prepares a file name for the disc: capital letters, the ending of the original art files swapped for that of the ready-made console files, and the closing mark added. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s8 c[5]; } Ext;
extern s8 D_800483B0[], D_800483C0[], D_800483C8[], D_800483D8[], D_800483E0[], D_800483F0[], D_80048400[], D_80048410[];
extern Ext D_800483B8, D_800483D0, D_800483E8, D_800483F8, D_80048408;
s32 strlen(s8 *);
s32 strcmp(s8 *, s8 *);
s8 *strcat(s8 *, s8 *);

#define SET(x) *(Ext *)(n + (s32)arg0 - 4) = x

s8 *cd_fix_file_name(s8 *arg0) {
    s32 n = strlen(arg0);
    s8 *e, *p;
    u8 c;

    if (arg0 != 0) {
        for (p = arg0; c = *p, *p != 0; p++) {
                if (c >= 'a' && c <= 'z') {
                    *p = c - 0x20;
                }
        }
    }
    e = arg0 + (n - 4);
    if (strcmp(e, D_800483B0) == 0) {
        SET(D_800483B8);
    } else if (strcmp(e, D_800483C0) == 0) {
        SET(D_800483B8);
    } else if (strcmp(e, D_800483C8) == 0) {
        SET(D_800483D0);
    } else if (strcmp(e, D_800483D8) == 0) {
        SET(D_800483E8);
    } else if (strcmp(e, D_800483E0) == 0) {
        SET(D_800483E8);
    } else if (strcmp(e, D_800483F0) == 0) {
        SET(D_800483F8);
    } else if (strcmp(e, D_80048400) == 0) {
        SET(D_80048408);
    }
    strcat(arg0, D_80048410);
    return arg0;
}
