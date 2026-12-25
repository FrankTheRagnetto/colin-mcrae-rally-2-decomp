/* cam_clear_cockpit_files - Forgets the loaded interior files of both players' cars before new cars are loaded. */
#include "m2c_macros.h"
typedef int s32;
extern s32 D_800DA984[2];

void cam_clear_cockpit_files(void) {
    s32 i;
    for (i = 0; i < 2; i++) D_800DA984[i] = 0;
}
