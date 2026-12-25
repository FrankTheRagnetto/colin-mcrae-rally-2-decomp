/* gfx_plan_stage_weather - When a stage loads, turns its starting and ending weather into figures: what falls from the sky, how heavily, how wet the road is, and between which points of the route the change happens. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern s32 D_800D8DBC[];
extern s32 D_800D8DE0[];
extern s32 D_800D8E04[];
extern s32 D_800E3F74;
extern s32 D_800E41D8;
extern s32 D_800E4204;
extern s32 D_800E4208;
extern s32 D_800E4228;
extern s32 D_800E424C;
extern s32 D_800E4250;
u8 track_get_stage(void);
typedef struct { s32 a, b, c, d; } Pair;
Pair *track_get_stage_weather(u8);
u32 trk_get_route_point_count(void);

void gfx_plan_stage_weather(void) {
    Pair *p = track_get_stage_weather(track_get_stage());
    s32 a, b, c, d;

    a = D_800D8DBC[p->a];
    D_800E41D8 = D_800D8DE0[p->a];
    D_800E3F74 = D_800D8DE0[p->b];
    d = D_800D8E04[p->a];
    c = D_800D8E04[p->b];
    D_800E4208 = c;
    D_800E4204 = d;
    b = D_800D8DBC[p->b];
    if (a == 0 && b != 0) {
        a = b;
        D_800E41D8 = 0;
    }
    if (a != 0 && b == 0) {
        D_800E3F74 = 0;
    }
    D_800E4228 = a;
    if (D_800E41D8 != D_800E3F74) {
        D_800E424C = trk_get_route_point_count() / 5;
        D_800E4250 = trk_get_route_point_count() - D_800E424C / 5;
    } else {
        D_800E424C = 0;
        D_800E4250 = 0;
    }
}
