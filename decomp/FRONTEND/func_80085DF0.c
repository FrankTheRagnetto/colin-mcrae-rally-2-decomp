/* menu_update_championship_records_page - Keeps the two-table records page moving; at the first of the three levels only the first table can be chosen, at the others both. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 p0[7]; u8 unk7; u8 p8[0x20]; s32 flags; } O;
extern u8 D_8009B330[];
s32 menu_get_records_level(void);
void menu_slide_title(u8 *);

void menu_update_championship_records_page(O *arg0) {
    if (menu_get_records_level() == 0) {
        arg0->unk7 = 0;
        arg0->flags &= 0xFFFEFFFF;
    } else {
        arg0->flags |= 0x10000;
    }
    menu_slide_title(D_8009B330);
}
