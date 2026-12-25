/* car_set_pad_port - Chooses which controller drives a given car, or none. */
typedef unsigned char u8; typedef int s32;
extern u8 D_800DE838[];

void car_set_pad_port(s32 arg0, u8 arg1) {
    D_800DE838[arg0] = arg1;
}
