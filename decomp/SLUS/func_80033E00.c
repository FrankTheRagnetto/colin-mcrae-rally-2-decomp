/* cd_index_folder_on_big_stack - Runs the indexing of a disc folder with a larger working space in main memory, because the game's usual one is small and very fast but would overflow. */
typedef unsigned char u8; typedef int s32;
s32 SetSp(s32);
void cd_index_folder_tree(s32, s32, u8);
extern s32 D_80049EB8;
extern s32 D_80049ED8;

void cd_index_folder_on_big_stack(s32 arg0, s32 arg1, u8 arg2) {
    if (D_80049ED8 != 0) {
        D_80049EB8 = SetSp(D_80049ED8);
    }
    cd_index_folder_tree(arg0, arg1, arg2);
    if (D_80049EB8 != 0) {
        SetSp(D_80049EB8);
        D_80049EB8 = 0;
    }
}
