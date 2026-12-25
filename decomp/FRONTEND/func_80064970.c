/* save_is_profile_file_valid - Checks that a player profile read from the memory card is whole: right signature, right size and matching check numbers at both ends. */
typedef int s32; typedef unsigned char u8;
typedef struct { s32 a; s32 b; s32 magic; s32 size; u8 pad[0x634]; s32 na; s32 nb; } S;

s32 save_is_profile_file_valid(S *p) {
    if (p->magic == 0x3E692D05 && p->size == 0x64C && p->na == ~p->a && p->nb == ~p->b) {
        return 1;
    }
    return 0;
}
