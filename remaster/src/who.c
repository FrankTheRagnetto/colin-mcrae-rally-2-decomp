/* who.c — whose car is being loaded (panda.c did not have the room). In 27 empty instructions of SLUS/80017C54, whose real entrance comes after them. */
#include "game.h"
s8 func_8001CF1C(s32 driver);                /* which computer driver, or -1 */
s32 driver = 0;
s32 loads(s32 who) {                         /* asked for the car of a driver: the last person asked for is who drives */
    if (func_8001CF1C(who) == -1) driver = who;
    return func_8001EA1C(who);
}
