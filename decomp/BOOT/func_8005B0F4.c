/* gfx_clear_after_movie - Paints one fixed rectangle of picture memory black, right after each opening film ends. */
typedef unsigned char u8;
typedef struct { u8 b[8]; } Name;
extern Name D_8005ADA0;
void gfx_clear_video_memory();

void gfx_clear_after_movie(void) {
    Name name = D_8005ADA0;

    gfx_clear_video_memory(&name);
}
