/* loading_get_texts_folder - Gives the name of the disc folder that holds the race texts, which is the main folder. */
typedef struct { char s[6]; } Name;
extern Name D_800481C0;
extern Name D_8004C604;

Name *loading_get_texts_folder(void) {
    D_8004C604 = D_800481C0;
    return &D_8004C604;
}
