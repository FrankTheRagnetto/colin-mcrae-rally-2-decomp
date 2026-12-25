/* save_init_card_library - Starts Sony's memory card system once at power-on and gets the picture that will be the icon of every save ready. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 b[0x20]; } A;
typedef struct { u8 b[0x80]; } B;
typedef struct { A a; B b; } Font;
extern u8 D_8001AE70[];
extern u8 D_8004B3C0;
extern Font D_8005A6A4;
void *gfx_find_tim_palette(void *, s32 *, void *);
void *gfx_find_tim_pixels(void *, s32 *, void *);
void MemCardInit(s32);
void MemCardStart(void);

static inline void load(void *p) {
    A *a;
    B *b;

    if (p != 0) {
        a = gfx_find_tim_palette(p, 0, 0);
        b = gfx_find_tim_pixels(p, 0, 0);
        D_8005A6A4.a = *a;
        D_8005A6A4.b = *b;
    }
}

void save_init_card_library(void) {
    if (D_8004B3C0 == 0) {
        MemCardInit(0);
        MemCardStart();
        D_8004B3C0 = 1;
        load(D_8001AE70);
    }
}
