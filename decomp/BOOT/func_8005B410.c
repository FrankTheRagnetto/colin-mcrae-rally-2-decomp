/* save_load_settings_at_boot - Reads the saved settings from the memory card in the first slot at power-on; if the file is sound it replaces the default options and moves the picture to the saved screen position. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s32 magic, size, n0, n1; u8 pad[0x1390]; s32 k0, k1; } Save;
typedef struct { u8 b[0x13A8]; } Blk;
extern s8 D_8005ADD8[];
extern s8 D_8005ADE8[];
extern s8 D_8005ADF4[];
extern s8 D_8005AE04[];
extern s8 D_8005AE14[];
extern s8 D_8006E05C[];
Save *save_get_settings_block(void);
u8 gfx_get_screen_offset_x(void);
u8 gfx_get_screen_offset_y(void);
void gfx_set_screen_position(u8, u8);
Save *sys_alloc_memory(s32);
void sprintf(s8 *, s8 *, s8 *);
void sys_free_memory(Save *);
void puts(s8 *);
s32 save_read_card_data(s8 *, s32, Save *, s32, s32);

static inline u8 valid(Save *s) {
    if (s->magic != 0x426C15B2) return 0;
    if (s->size != 0x13A8) return 0;
    if (s->n0 != ~s->k0) return 0;
    if (s->n1 != ~s->k1) return 0;
    return 1;
}

void save_load_settings_at_boot(void) {
    Save *dst = save_get_settings_block();
    u8 ok = 0;
    Save *buf;
    s32 r;

    puts(D_8005ADD8);
    if (dst != 0) {
        buf = sys_alloc_memory(0x2000);
        if (buf != 0) {
            sprintf(D_8006E05C, D_8005ADE8, D_8005ADF4);
            r = save_read_card_data(D_8006E05C, 0, buf, 0, 0x13A8);
            if (r != 0 && r != 5) {
                r = save_read_card_data(D_8006E05C, 0, buf, 0, 0x13A8);
            }
            if (r == 0 && valid(buf)) {
                ok = 1;
                *(Blk *)dst = *(Blk *)buf;
                gfx_set_screen_position(gfx_get_screen_offset_x(), gfx_get_screen_offset_y());
            }
            sys_free_memory(buf);
        }
    }
    if (ok) puts(D_8005AE04); else puts(D_8005AE14);
}
