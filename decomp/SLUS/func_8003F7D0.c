/* gfx_find_tim_palette - Finds the colour table inside a picture in Sony's TIM format, with its place in video memory; nothing if the picture has none. */
typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s32 id; s32 flags; s32 unk8; RECT r; } TIM;

void *gfx_find_tim_palette(TIM *arg0, s32 *arg1, RECT *arg2) {
    if (arg0->id == 0x10) {
        if (arg1 != 0) {
            *arg1 = arg0->flags;
        }
        if (arg0->flags & 8) {
            if (arg2 != 0) {
                *arg2 = arg0->r;
            }
            return arg0 + 1;
        }
    }
    return 0;
}
