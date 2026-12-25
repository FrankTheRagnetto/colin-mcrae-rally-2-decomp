/* text_load_service_texts - Prepares the texts of the service area in the chosen language and books their clean-up for when it closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 v[5]; } L;
extern L D_8005B4F0;
extern s32 D_80075D90;
extern s32 D_80084770[];
u8 text_get_language(void);
void text_build_line_table(s32, s32, s32 *);
void sys_register_cleanup(s32 (*)(void), s32);
s32 text_free_service_texts(void);

static inline s32 go(s32 *p) {
    if (p == NULL) return 0;
    text_build_line_table(1, 0x13B, p);
    sys_register_cleanup(text_free_service_texts, 0);
    return 1;
}
#define R return go(&D_80075D90);

s32 text_load_service_texts(void) {
    L l = D_8005B4F0;
    s32 *p; u8 i;

    i = text_get_language(); D_80075D90 = D_80084770[i];
    R
}

