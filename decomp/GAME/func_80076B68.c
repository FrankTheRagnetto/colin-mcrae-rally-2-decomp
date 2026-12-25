/* car_check_walls - Tests a car against the invisible lines around it: most are walls it bounces off or scrapes, others are rough ground, or put the car back on the road at once or after 25 ticks. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct Wall {
    struct Wall *next;
    s32 x0, z0, x1, z1;
    s16 y0, y1;
    s32 type;
} Wall;
typedef struct { u8 pad[0x18]; Wall *walls; } Sector;
typedef struct {
    u8 pad0[0x2A4]; V pos;
    u8 pad1[0x580 - 0x2B0]; V vel;
    u8 pad2[0x70C - 0x58C]; s32 speed;
    u8 pad3[0xA24 - 0x710]; s32 timer;
    u8 pad4[0xA9C - 0xA28]; s16 sector;
    u8 pad5[0xABA - 0xA9E]; s8 id;
    u8 pad6[0xAE2 - 0xABB]; s8 cooldown;
    u8 pad7[0xB17 - 0xAE3]; u8 hit;
} Car;
extern s16 D_80013140[];
extern Sector *D_8005837C;
extern s32 D_800D6CD0[];
extern Car *D_800DA5B8;
extern s32 D_800DA5BC;
extern Wall *D_800DA5C0;
extern s32 D_800DA5E8;
extern s32 D_800DA5F0;
extern s32 D_800DA5F4;
extern s32 D_800DA5F8;
extern s32 D_800DA5FC;
extern s32 D_800DA600;
extern V D_800DA60C;
extern V D_800DA61C;
extern V D_800DA62C;
extern u8 D_800DA638;
extern u8 D_800DA639;
extern V D_800DA64C;
extern V D_800DA65C;
extern V D_800DA66C;
extern u8 D_800DA678;
s32 car_is_crossing_line(u8);
void * car_get_collision_box(s32);
s32 math_mul_fixed(s32, s32);
u8 car_is_clear_of_wall_height(void);
u8 car_check_wall_ends(s32);
u8 car_hit_wall(s32, s32);
void car_apply_rough_ground(Car *);
void math_divide_vector(V *, V *, s32);
void car_handle_impact(Car *, V *, V *, s32, s32, s32);
#define KIND(t) (((t) << 16) >> 26)
#define ABS(a) ((a) < 0 ? -(a) : (a))

void car_check_walls(Car *car, s32 arg1)
{
    u8 side[2];
    u8 near;
    s16 ang;
    V save;

    D_800DA5B8 = car;
    D_800DA5BC = (s32)car_get_collision_box(car->id);
    D_800DA5B8->cooldown--;
    if (D_800DA5B8->cooldown < 0) D_800DA5B8->cooldown = 0;
    D_800DA5E8 = 0;
    if (D_800DA5B8->sector == -1) return;
    D_800DA5C0 = D_8005837C[D_800DA5B8->sector].walls;
    D_800DA600 = math_mul_fixed(D_800DA5B8->speed, 0x13333);
    while (D_800DA5C0 != 0) {
        near = 1;
        D_800DA60C.x = D_800DA5C0->x0;
        D_800DA60C.z = D_800DA5C0->z0;
        D_800DA61C.x = D_800DA5C0->x1;
        D_800DA61C.z = D_800DA5C0->z1;
        D_800DA639 = 0;
        D_800DA5F0 = D_800DA60C.x - D_800DA5B8->pos.x;
        D_800DA5F4 = D_800DA60C.z - D_800DA5B8->pos.z;
        D_800DA5F8 = D_800DA61C.x - D_800DA5B8->pos.x;
        D_800DA5FC = D_800DA61C.z - D_800DA5B8->pos.z;
        side[0] = side[1] = 0;
        if ((D_800DA5F0 >= 0 && D_800DA5F8 >= 0) || (D_800DA5F0 < 0 && D_800DA5F8 < 0)) side[0] = 1;
        if ((D_800DA5F4 >= 0 && D_800DA5FC >= 0) || (D_800DA5F4 < 0 && D_800DA5FC < 0)) side[1] = 1;
        if (side[0]) {
            if (ABS(D_800DA5F0) >= D_800DA600 && ABS(D_800DA5F8) >= D_800DA600) near = 0;
        }
        if (near) {
            if (side[1]) {
                if (ABS(D_800DA5F4) >= D_800DA600 && ABS(D_800DA5FC) >= D_800DA600) near = 0;
            }
            if (near) {
                D_800DA60C.y = D_800DA5C0->y0 << 11;
                D_800DA61C.y = D_800DA5C0->y1 << 11;
                ang = math_mul_fixed((u8)D_800DA5C0->type << 16, 0x1CCCC) / 360 >> 4;
                D_800DA62C.x = D_80013140[ang & 0xFFF] << 2;
                D_800DA62C.y = 0;
                D_800DA62C.z = D_80013140[(ang + 0x400) & 0xFFF] << 2;
                D_800DA638 = 1;
                switch (KIND(D_800DA5C0->type)) {
                case 0: case 1: case 7: case 8: case 9: case 10: case 11:
                    break;
                case 6:
                    if (!car_is_clear_of_wall_height()) {
                        if (car_is_crossing_line(1) & 0xFF) D_800DA5B8->hit = 1;
                    }
                    break;
                case 24:
                    if (!car_is_clear_of_wall_height()) {
                        if (car_is_crossing_line(1) & 0xFF) {
                            if (D_800DA5B8->timer == 0 && D_800DA5B8->hit == 0) D_800DA5B8->timer = 0x190000;
                        }
                    }
                    break;
                case 23:
                    if (!car_is_clear_of_wall_height()) {
                        if (car_is_crossing_line(1) & 0xFF) car_apply_rough_ground(D_800DA5B8);
                    }
                    break;
                default:
                    if (!car_is_clear_of_wall_height()) {
                        if ((D_800DA5C0->type & 0x100) && car_check_wall_ends(KIND(D_800DA5C0->type))) {
                            u8 on = 1;
                            if ((D_800DA5C0->type & 0xFC00) == 0x6400) D_800DA5B8->hit = on;
                        }
                        if (car_hit_wall(KIND(D_800DA5C0->type), arg1)) {
                            u8 on = 1;
                            if ((D_800DA5C0->type & 0xFC00) == 0x6400) D_800DA5B8->hit = on;
                        }
                    }
                    break;
                }
            }
        }
        if (D_800DA639) {
            save = D_800DA5B8->vel;
            D_800DA5B8->vel = D_800DA66C;
            math_divide_vector(&D_800DA5B8->vel, &D_800DA5B8->vel, 0x10000 - D_800D6CD0[KIND(D_800DA5C0->type)]);
            if (D_800DA5B8->cooldown <= 0) {
                car_handle_impact(D_800DA5B8, &D_800DA64C, &D_800DA65C, 0, D_800DA678, 0);
            }
            D_800DA5B8->vel = save;
            D_800DA5B8->cooldown = 10;
        }
        D_800DA5C0 = D_800DA5C0->next;
    }
    if (D_800DA5B8->timer > 0) {
        D_800DA5B8->timer -= 0x10000;
        if (D_800DA5B8->timer < 0) D_800DA5B8->timer = 0;
        if (D_800DA5B8->timer == 0) D_800DA5B8->hit = 1;
    }
}
