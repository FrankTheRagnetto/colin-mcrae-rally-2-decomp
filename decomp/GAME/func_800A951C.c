/* gfx_set_particle_car - Marks a new particle with the number of the car that threw it up, so it can follow that car. */
typedef short s16; typedef int s32;
void gfx_set_particle_car(void *arg0, s32 arg1, s32 *arg2) {
    s32 v = *arg2;
    *(s16 *)((char *)arg0 + 0x44) = v;
}
