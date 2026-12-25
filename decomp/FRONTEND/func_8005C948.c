/* menu_save_button_layout - Confirms the button page: stores the seven button choices in the controller's saved settings. */
typedef short s16; typedef unsigned char u8;
typedef struct { u8 p[0x38]; s16 a, b, c, d, e, f, g; } S;
extern S D_8009A3DC;
extern S *D_8009A424;
extern S D_8009A428;

void menu_save_button_layout(void) {
    D_8009A428.a = D_8009A3DC.a;
    D_8009A428.b = D_8009A3DC.b;
    D_8009A428.c = D_8009A3DC.c;
    D_8009A428.d = D_8009A3DC.d;
    D_8009A428.e = D_8009A3DC.e;
    D_8009A428.f = D_8009A3DC.f;
    D_8009A428.g = D_8009A3DC.g;
    D_8009A424->a = D_8009A3DC.a;
    D_8009A424->b = D_8009A3DC.b;
    D_8009A424->c = D_8009A3DC.c;
    D_8009A424->d = D_8009A3DC.d;
    D_8009A424->e = D_8009A3DC.e;
    D_8009A424->f = D_8009A3DC.f;
    D_8009A424->g = D_8009A3DC.g;
}
