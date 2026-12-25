/* loading_get_program_folder - Gives the name of the disc folder that holds the separate parts of the program (menus, race and so on). */
typedef struct { char s[6]; } Name;
extern Name D_800481C0;
extern Name D_8004C604;

Name *loading_get_program_folder(void) {
    D_8004C604 = D_800481C0;
    return &D_8004C604;
}
