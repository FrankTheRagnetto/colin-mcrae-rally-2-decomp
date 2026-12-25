/* menu_get_service_page - Tells which page of the service area is on screen now; when there is no save page, the last page still gets its own number. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 pad[6]; s8 count; } Menu;
extern s32 D_8007C1DC[];
s32 race_get_game_mode(void);
Menu *menu_service_get_main(void);

s32 menu_get_service_page(void) {
    s32 i;

    for (i = 0; i < menu_service_get_main()->count; i++) {
        if (D_8007C1DC[i] != 3) {
            if ((race_get_game_mode() & 0xFF) && i == 4) {
                i = 5;
            }
            return i;
        }
    }
    return 0;
}
