/* save_request_card_check - Makes the game check both memory cards again from the beginning. */
typedef int s32;
extern s32 D_8004E048[];
extern s32 D_8004FE04[];

void save_request_card_check(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_8004FE04[i] = 0;
        D_8004E048[i] = 0x8000;
    }
}
