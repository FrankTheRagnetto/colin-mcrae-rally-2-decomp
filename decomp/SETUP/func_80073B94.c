/* menu_init_effects - Sets how many opening effects the service-area screens use and puts them all back to not started. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a, b, c, d, e; } S;
extern s32 D_8007CD7C;
extern S D_8007CD80[];
void menu_init_effects(s32 arg0) {
    s32 i;
    D_8007CD7C = arg0;
    for (i = 0; i < arg0; i++) {
        D_8007CD80[i].a = D_8007CD80[i].b = D_8007CD80[i].c = 0;
        D_8007CD80[i].d = 0;
    }
}
