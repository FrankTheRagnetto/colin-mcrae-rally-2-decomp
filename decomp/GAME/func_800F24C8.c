/* car_check_car_collisions - Compares every pair of cars and, when two touch, handles the crash. Cars just put back on the road cannot be hit for the first two seconds, nor until they are clear of others; the ghost never collides. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 a, b, c; } S3;
typedef struct { s16 at; S3 near; } Cells;
typedef struct { s32 k[0x94 / 4]; } Poly;
typedef struct {
    u8 pad0[0x244]; V3 w[8]; V3 pos; u8 pad2B0[0x6C]; V3 m[3]; u8 pad340[0x3CC]; s32 rad; u8 pad710[0x208]; s32 k918, k91C;
    u8 pad920[0x17C]; Cells cells; u8 padAA4[0x16]; s8 id; u8 padABB[0x60]; u8 bB1B, bB1C; u8 padB1D[3];
} Car;
extern s32 D_800D6EC0;
extern Poly D_800DB838[];
extern u8 D_800DBBB0;
extern Poly *D_800DBBBC, *D_800DBBD8;
extern u8 D_800DBBDC[];
extern u8 D_800DBBE4[][6];
extern u8 D_800DE39C;
s32 math_mul_fixed(s32, s32);
u8 race_is_cheat_on(s32);
u8 race_is_arcade(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_championship_finale(void);
void car_build_collision_box(Poly *, V3 *, V3 *, V3 *);
void car_take_cheat_shot_hit(Car *, Poly *);
u8 car_separate_touching_cars(Car *, Car *);
void car_apply_crash_between_cars(Car *, Car *);
#define ABS(v) ((v) < 0 ? -(v) : (v))
#define SUB(o, a, b) (o)->x = (a)->x - (b)->x; (o)->y = (a)->y - (b)->y; (o)->z = (a)->z - (b)->z

static __inline__ void sub(V3 *o, V3 *a, V3 *b) { SUB(o, a, b); }

static __inline__ u8 close(Car *a, Car *b) {
    V3 d;
    s32 ra, rb, r;

    ra = a->rad;
    rb = b->rad;
    sub(&d, &a->pos, &b->pos);
    r = ra + rb;
    if (ABS(d.x) > r || ABS(d.y) > r || ABS(d.z) > r) return 0; 
    return math_dot_product(&d, &d) < math_mul_fixed(ra + rb, ra + rb);
}

void car_check_car_collisions(Car *cars, s16 *list, s16 n) {
    Cells ca, cb;
    u8 touch[6];
    s32 i, j, k, l;
    Car *a, *b;
    u8 hit;
    s16 *p, *q;
 
    for (i = 0; i < 6; i++) {
        D_800DBBDC[i] = 0;
        touch[i] = 0;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            hit = 0;
            a = &cars[list[i]];
            b = &cars[list[j]];
            ca.at = a->cells.at;
            ca.near = a->cells.near;
            cb.at = b->cells.at;
            cb.near = b->cells.near;
            for (k = 0, q = (s16 *)&cb; k < 4; k++, q++) {
                for (l = 0; l < 4; l++) {
                    if (((s16 *)&ca)[l] == *q) {
                        hit = 1;
                        break;
                    }
                }
                if (hit) break;
            }
             if (hit) {
                    if (close(a, b)) {
                        l = i ^ 0x12345; l = i ^ 0x23456; l = i ^ 0x34567;touch[a->id] = touch[b->id] = 1;
                        if (a->bB1B == 0 && b->bB1B == 0 && a->bB1C == 0 && b->bB1C == 0) {

                            D_800DBBD8 = &D_800DB838[list[i]];
                            D_800DBBBC = &D_800DB838[list[j]];
                            car_build_collision_box(D_800DBBD8, a->m, &a->pos, a->w);
                            l = j ^ 0x12345; l = j ^ 0x23456; l = j ^ 0x34567;
                            car_build_collision_box(D_800DBBBC, b->m, &b->pos, b->w);
                            hit = car_separate_touching_cars(a, b);
                            D_800DE39C = 0; 
                            if (hit) {
                                D_800DBBE4[a->id][D_800DBBDC[a->id]] = b->id;
                                D_800DBBDC[a->id]++;
                                D_800DBBE4[b->id][D_800DBBDC[b->id]] = a->id;
                                D_800DBBDC[b->id]++;
                                car_apply_crash_between_cars(a, b);
                                D_800DE39C = 1;
                            }
                        }
                    }
            }
            D_800DBBB0 = hit;
        }
    }
    i = n;
    for (i--; i >= 0; i--) {
        a = &cars[list[i]];
        if (a->bB1B != 0) {
            if (a->k918 == 0) {
                if (touch[a->id] == 0) a->bB1B = 0;
            } else {
                a->k918 -= D_800D6EC0;
                if (a->k918 < 0) a->k918 = 0;
            }
            a->k91C += math_mul_fixed(D_800D6EC0, 0x4000);
        } else {
            a->k91C = 0;
        }
    }
    if ((race_is_championship_finale() || race_is_arcade() || race_is_head_to_head_stage()) && race_is_cheat_on(0)) {
        i = n;
    for (i--; i >= 0; i--) {
            a = &cars[list[i]];
            D_800DBBD8 = &D_800DB838[list[i]];
            car_build_collision_box(D_800DBBD8, a->m, &a->pos, a->w);
            car_take_cheat_shot_hit(a, D_800DBBD8);
        }
    }
}
