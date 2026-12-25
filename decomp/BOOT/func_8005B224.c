/* gfx_present_empty_boot_scene - Puts up one new picture of the empty start-up scene; the step that should have drawn the scene does nothing in the finished game. (a best reading, not sure) */
typedef unsigned char u8;
        typedef short s16;
        typedef int s32;
typedef struct {
    u8 r, g, b, a;
        } Col;
typedef struct {
    s16 x, y, w, h;
        } Rect;
typedef struct {
    s32 f0, f4, w, h;
        u8 p10[0x88];
        } View;
extern Rect *D_80049A00;
extern u8 D_80056BB0[];
extern Col D_8005ADD0;
extern Col D_8005ADD4;
extern s32 D_8005CE6C;
extern s32 D_8005CE70;
void sys_fill_memory(void *, s32, s32);
void gfx_stub_before_view_draw(s32, s32, void *, s32);
void gfx_present_frame(void);

static inline View vi(void) {
    View v;
    View *p;
    p = &v;
    sys_fill_memory(p, 0, sizeof(View));
    p = &v;
    p->w = D_80049A00->w;
    p->h = D_80049A00->h;
    return *p;
    }
static inline void draw(void) {
    Col c0 = D_8005ADD0;
    Col c1 = D_8005ADD4;
    gfx_stub_before_view_draw(D_8005CE70, D_8005CE6C, D_80056BB0, 0);
    }
void gfx_present_empty_boot_scene(void) {
    View view;
    view = vi();
    draw();
    gfx_present_frame();
    }