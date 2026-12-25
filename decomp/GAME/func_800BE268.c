/* trk_reset_knocked_objects - Stands every knocked-down roadside object up again and hides the moving copies. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a, b, pos; } Obj;
typedef struct { Obj *o; s32 x; } Ent;
typedef struct { char pad[0x70]; s32 v; } Q;
typedef struct { s32 a; Q *q; char pad[0x50]; } R;
extern s8 D_800E19D0;
extern R D_800E1A3C[];
s32 trk_get_all_knockable_objects(Ent **);
s16 car_get_count(void);
u8 trk_is_object_standing(Ent **, s32);
void trk_set_object_standing(Ent **, s32, s32);
u8 *car_get(s32);
s32 race_get_view_count(void);
void trk_reset_knocked_objects(void) {
    Ent *list;
    Ent *e;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    n = trk_get_all_knockable_objects(&list);
    for (i = 0; i < car_get_count(); i++) {
        for (j = 0; j < n; j++) {
            e = &list[j];
            if (!trk_is_object_standing(&e, i)) {
                trk_set_object_standing(&e, i, 1);
                if (car_get(i)[0xB1C] == 0 && race_get_view_count() == 1) {
                    e->o->pos += 0x03E80000;
                }
            }
        }
    }
    D_800E19D0 = 0;
    for (k = 0; k < 4; k++) {
        if (D_800E1A3C[k].q != 0) {
            D_800E1A3C[k].q->v += 0xD8F00000;
        }
    }
}
