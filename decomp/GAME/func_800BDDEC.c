/* trk_knock_down_object - Reacts when a car hits a breakable roadside object: hides the standing one and starts a moving copy; at most four move at once, and the one farthest from the cars is reused. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; s32 pad; } Vec;
typedef struct { s32 unk0; s32 unk4; s32 unk8; } Obj;
typedef struct { Obj **obj; u8 pad4[0x4C]; s32 cell; s32 unk54; } Slot;
typedef struct { s32 x; s32 z; u8 pad[0x14]; } Ent;
typedef struct { u8 pad0[0x2A4]; Vec pos; u8 pad2B4[0x868]; u8 unkB1C; } Car;
extern Ent *D_8005837C;
extern u8 D_800E19D0;
extern u8 D_800E19D4[];
extern Slot D_800E1A3C[];
extern s32 D_800E1B9C[][6];
u8 trk_is_object_standing(Obj ***, s32);
void trk_set_object_standing(Obj ***, s32, u8);
Car *car_get(s32);
s32 race_get_view_count(void);
void trk_launch_hit_object(Slot *, s32);
void trk_get_object_position(Vec *, Slot *);
s16 car_get_count(void);
void math_divide_vector(Vec *, Vec *, s32);
s32 math_vector_length(Vec *);
s32 math_mul_fixed(s32, s32);
void trk_restore_knocked_object(Obj **, s32);
#define ABS(x) ((x) < 0 ? -(x) : (x))

void trk_knock_down_object(Obj **arg0, s32 arg1, s32 arg2) {
    Vec a;
    Vec d;
    s32 i;
    s32 j;
    s32 m;
    s32 best;
    s32 cell;
    s32 max;
    u8 cnt;

    if (trk_is_object_standing(&arg0, arg2)) {
        trk_set_object_standing(&arg0, arg2, 0);
        if (car_get(arg2)->unkB1C == 0 && race_get_view_count() == 1) {
            (*arg0)->unk8 += -0x3E80000;
        }
    }
    if (car_get(arg2)->unkB1C == 0) {
        Slot *slots = D_800E1A3C;
        u8 *n = &D_800E19D0;

        if (D_800E19D0 < 4) {
            slots[D_800E19D0].obj = arg0;
            slots[D_800E19D0].cell = arg1;
            trk_launch_hit_object(&slots[D_800E19D0], arg2);
            D_800E19D0++;
        } else {
            for (i = 0; i < *n; i++) {
                cell = slots[i].cell;
                trk_get_object_position(&a, &slots[i]);
                a.x += D_8005837C[cell].x;
                a.z += D_8005837C[cell].z;
                for (j = 0; j < car_get_count(); j++) {
                    d.x = car_get(j)->pos.x - a.x;
                    d.y = car_get(j)->pos.y - a.y;
                    d.z = car_get(j)->pos.z - a.z;
                    m = ABS(d.x) > ABS(d.z) ? d.x : d.z;
                    m = ABS(m);
                    if (m >= 0x290) {
                        math_divide_vector(&d, &d, m);
                        d.y = 0;
                        D_800E1B9C[i][j] = math_vector_length(&d);
                        D_800E1B9C[i][j] = math_mul_fixed(D_800E1B9C[i][j], m);
                    } else {
                        D_800E1B9C[i][j] = 0;
                    }
                }
                D_800E19D4[i] = 0;
            }
            for (j = 0; j < car_get_count(); j++) {
                max = D_800E1B9C[0][j];
                best = 0;
                for (i = 1; i < *n; i++) {
                    if (max < D_800E1B9C[i][j]) {
                        max = D_800E1B9C[i][j];
                        best = i;
                    }
                }
                D_800E19D4[(u8)best]++;
            }
            cnt = D_800E19D4[0];
            best = 0;
            for (i = 1; i < *n; i++) {
                if (cnt < D_800E19D4[i]) {
                    cnt = D_800E19D4[i];
                    best = i;
                }
            }
            for (i = 0; i < 6; i++) {
                trk_restore_knocked_object(slots[(u8)best].obj, i);
            }
            slots[(u8)best].obj = arg0;
            slots[(u8)best].cell = arg1;
            trk_launch_hit_object(&slots[(u8)best], arg2);
        }
    }
}
