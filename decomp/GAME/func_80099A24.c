/* car_check_ground_impacts - Goes through every car in the race and checks whether it has come down hard on the ground, which adds damage, sound and vibration. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 b[0xB20]; } Rec;
void car_scrape_underside(Rec *);

void car_check_ground_impacts(Rec *arg0, s16 *arg1, s16 arg2) {
    s32 unused[18];
    s32 i = arg2;

    while (--i >= 0) {
        car_scrape_underside(&arg0[arg1[i]]);
    }
}
