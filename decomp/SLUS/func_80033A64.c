/* cd_index_folder_tree - Builds the quick index of the disc files under one folder, starting from the disc's main folder; it counts the folders done and refuses more than expected. */
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u16 n; u8 b, c; s32 magic; } M;
extern M *D_8001AE6C;
extern s8 D_80048874[], D_800488B4[], D_800488E4[], D_80048908[], D_80048938[];
extern s32 D_80049EB0;
extern s8 *D_80049EB4;
extern s8 D_80054B6C[];
extern s32 D_800584E0[];
void sprintf();
void cd_wait_file_load(void);
s32 cd_select_file(s32, s32 *, u8);
void cd_start_read(s32, u8 *);
void puts(s8 *);
void cd_index_folder(s8 *, s32, u8);
s32 strlen(s8 *);
void strcpy(s8 *, s8 *);
void CdIntToPos(s32, s32 *);

void cd_index_folder_tree(s8 *arg0, s32 arg1, u8 arg2) {
    u8 buf[0x800];
    s8 name[0x68];
    u8 *p;

    if (D_8001AE6C->magic != 0x12345678) {
        D_8001AE6C->c = arg1;
        D_8001AE6C->b = 0;
        D_8001AE6C->n = 0;
        D_8001AE6C->magic = 0x12345678;
    }
    if (arg2) {
        sprintf(D_80054B6C, D_800488B4, arg0);
    } else {
        sprintf(D_80054B6C, D_800488E4, arg0);
    }
    puts(D_80054B6C);
    if (D_8001AE6C->c == arg1 && D_8001AE6C->b < arg1) {
        strcpy(name, arg0);
        if (name[strlen(name) - 1] == '\\') {
            name[strlen(name) - 1] = 0;
        }
        D_80049EB4 = name;
        D_80049EB0 = strlen(name);
        CdIntToPos(0x10, D_800584E0);
        D_800584E0[1] = 0x800;
        if (cd_select_file(0, D_800584E0, 1) != 0) {
            p = buf;
            cd_start_read(0x800, p);
            cd_wait_file_load();
            cd_index_folder(D_80048874, p[0x9E] | (p[0x9F] << 8) | (p[0xA0] << 16) | (p[0xA1] << 24), arg2);
        }
        D_8001AE6C->b++;
        sprintf(D_80054B6C, D_80048908, D_8001AE6C->n, D_8001AE6C->n * 8, D_8001AE6C->n * 8);
        puts(D_80054B6C);
    } else {
        puts(D_80048938);
    }
}
