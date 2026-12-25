/* lap.c — a lap is done: counted, and offered as a record. After corner.c, in the place of GAME/800F70C4: arcade only. */
#include "records.h"
s32 func_80022A00(s32 car, s32 driver);      /* the game's own track record */

static void count(const u8 *name, u32 car, s32 track) {
    s32 i;
    for (i = 0; i < DRIVERS; i++) {
        Laps *l = &RECS->laps[i];
        if (!l->name[0]) { l->name[0] = name[0]; l->name[1] = name[1]; l->name[2] = name[2]; }
        if (l->name[0] != name[0] || l->name[1] != name[1] || l->name[2] != name[2]) continue;
        if (car < CARS && l->car[car] < 0xFFFF) l->car[car]++;
        if (l->track[track] < 0xFFFF) l->track[track]++;
        return;
    }
}

/* in the place of 80022A00, at every lap of an arcade race by a player */
s32 rec_lap(s32 car, s32 driver) {
    s32 mine = func_80022A00(car, driver);
    u32 *result = func_8001EF04(driver);
    s32 track = D_80050584.group * 3 + D_80050584.race;
    s32 model = func_8001EA1C(driver);
    rec_new[car] = 0;
    if ((u32)track < TRACKS) {
        count(func_8001E2B4(driver), model, track);
        rec_new[car] = offer(track, model, result[8], func_8001E2B4(driver), func_8001EA9C(driver), today(RECS->today));
        func_8001CB9C();                     /* a counted lap is worth saving too */
    }
    return mine;
}
