/* cd_index_folder - Reads a folder of the disc and adds each of its files to the quick index, going down into the folders inside it when asked. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern s8 D_800488B0[];
extern s32 D_80049EB0;
extern s8 *D_80049EB4;
extern u8 D_800584E0[];
void cd_wait_file_load(void);
s32 cd_select_file(s32, void *, u8);
void cd_start_read(s32, u8 *);
void cd_add_file_to_index(s8 *, s32, s32);
s32 strlen(s8 *);
void strcpy(s8 *, s8 *);
void strcat(s8 *, s8 *);
void CdIntToPos(s32, void *);
s32 strncmp(s8 *, s8 *, s32);
void strncat(s8 *, u8 *, s32);

static inline u8 *next(u8 **pp) {
    u8 *e = *pp;
    if (*e == 0) {
        return 0;
    } else {
        *pp = e + *e;
    }
    return e;
}
#define GET32(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))

void cd_index_folder(s8 *path, s32 lba, u8 all) {
    s8 name[0x68];
    u8 sec[0x800];
    u8 *p = sec;
    u8 *e;
    s32 n = strlen(path);

    if (n != 0 && D_80049EB0 != 0 && strncmp(path, D_80049EB4, n) != 0 &&
        strncmp(path, D_80049EB4, D_80049EB0) != 0) {
        return;
    }
    CdIntToPos(lba, D_800584E0);
    if (cd_select_file(0, D_800584E0, 1) == 0) return;
    cd_start_read(0x800, p);
    cd_wait_file_load();
    do {
        e = next(&p);
        if (e != 0 && e[0x20] >= 2) {
            strcpy(name, path);
            strcat(name, D_800488B0);
            strncat(name, &e[0x21], e[0x20] + 1);
            if (e[0x19] & 2) {
                if (all || strncmp(path, D_80049EB4, D_80049EB0) != 0) {
                    cd_index_folder(name, GET32(&e[2]), all);
                }
            } else if (strncmp(path, D_80049EB4, D_80049EB0) == 0) {
                cd_add_file_to_index(name, GET32(&e[2]), GET32(&e[10]));
            }
        }
    } while (e != 0);
}
