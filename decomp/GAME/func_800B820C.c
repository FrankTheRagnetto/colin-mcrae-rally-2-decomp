/* replay_restore_start_state - Puts the car back exactly as it was when the recording began: position, movement, damage and place on the route, with the roadside objects standing again. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 a[15]; s32 b[15]; s32 c[15]; s32 d[0xF4]; } Body;
typedef struct { s32 w[12]; } Mat;
typedef struct { u8 pad0[0x48]; Mat m; } Node;
typedef struct { Node *node; s32 w[35]; } Wheel;
typedef struct { s32 w[6]; } Pos;
typedef struct { Wheel wheel; Mat m; } WheelSave;
typedef struct { Body body; u8 car[0xB20]; Pos pos; WheelSave w[1]; } Save;
void cam_reset_draw_distance(s32);
void car_rebuild_damage(u8 *);
Body *car_get_damage_record(s32);
u8 *car_get(s32);
Wheel *car_get_extra_part(s32, s32);
s32 car_get_extra_part_count(void);
void replay_restore_car_record(u8 *, u8 *);
void trk_reset_knocked_objects(void);
Pos *trk_get_car_route_record(s32);
void trk_reset_weather(void);

static inline WheelSave *get(Save *s, s32 i) { return &s->w[i]; }
static inline void put(Wheel *w, WheelSave *s) { Node *n = w->node; *w = s->wheel; w->node = n; n->m = s->m; }

void replay_restore_start_state(Save *arg0, u8 arg1) {
    s32 a[15], b[15], c[15];
    u8 *car;
    Body *p;
    s32 j;
    s16 i;
    Wheel *w;
    Node *n;
    WheelSave *s;
    u32 q;

    car = car_get(arg1);
    car_rebuild_damage(car);
    replay_restore_car_record(arg0->car, car);
    if (car[0xAED] != 0) {
        p = car_get_damage_record(arg1);
        for (j = 0; j < 15; j++) {
            a[j] = p->a[j];
            b[j] = p->b[j];
            c[j] = p->c[j];
        }
        *p = arg0->body;
        for (j = 0; j < 15; j++) {
            p->a[j] = a[j];
            p->b[j] = b[j];
            p->c[j] = c[j];
        }
    }
    if (arg1 == 0) {
        for (i = 0; i < car_get_extra_part_count(); i++) {
            w = car_get_extra_part(arg1, i); s = (WheelSave *)(i * 0xC0 + (u32)arg0); s = (WheelSave *)((u8 *)s + 0xFBC);
            n = w->node; *w = s->wheel; w->node = n; n->m = s->m;
        }
    }
    *trk_get_car_route_record(arg1) = arg0->pos;
    trk_reset_weather();
    trk_reset_knocked_objects();
    cam_reset_draw_distance(arg1);
}
