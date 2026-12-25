/* car_get_rally_default_setup - Finds the standard car set-up for the current rally; the ghost car uses it. */
typedef unsigned char u8;
extern u8 track_get_rally(void);
extern u8 D_80049960[][7];
u8 *car_get_rally_default_setup(void) {
    return D_80049960[track_get_rally()];
}
