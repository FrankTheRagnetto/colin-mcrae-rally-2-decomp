/* gfx_get_view_area - Gives the area of the screen that belongs to a player: the whole screen when there is one view, otherwise their half, stacked or side by side. */
typedef int s32; typedef unsigned char u8;
typedef struct { s32 a, b; } P;
extern P D_800D8D74;
extern P D_800D8D7C[];
extern P D_800D8D8C[];
u8 gfx_is_split_stacked(void);
u8 race_get_view_count(void);
u8 race_is_shared_results_stage(void);
void gfx_update_view_areas(void);

P *gfx_get_view_area(s32 arg0) {
    gfx_update_view_areas();
    if (race_get_view_count() == 1 || race_is_shared_results_stage()) {
        return &D_800D8D74;
    }
    if (!gfx_is_split_stacked()) {
        return &D_800D8D8C[arg0];
    }
    return &D_800D8D7C[arg0];
}
