/* gfx_get_sun_screen_position - Hands back where the sun falls on the screen. */
typedef int s32;
typedef struct { s32 a, b; } Pair;
extern Pair D_800D6A64;

void gfx_get_sun_screen_position(Pair *arg0) {
    *arg0 = D_800D6A64;
}
