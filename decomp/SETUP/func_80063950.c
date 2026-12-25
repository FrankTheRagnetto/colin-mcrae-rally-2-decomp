/* car_prepare_dentable_body - Prepares the car model in the service area for showing dents: lists its body parts, measures them, closes the gaps in the list and links each to its clean copy. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct Node { s32 p0; struct Node *next, *child; u8 pad[8]; u8 type; } Node;
typedef struct {
    s32 a[15]; Node *n[15]; s32 c[15]; V d[15]; V e[15]; s32 x21C, x220, x224, x228; u8 p0[0x24C - 0x22C]; s16 h[15]; u8 cnt; u8 p1[15]; u8 done; u8 p2;
} Model;
typedef struct { s32 p0; Node *root; u8 pad[0x14]; } Car;
extern Car D_80078F30[];
extern s32 *D_8007A120[];
extern Model D_8007A150[];
extern u8 *D_8007BF20[];
void sys_fill_memory(void *, s32, s32);
void car_measure_body_part(Node *, Model *);
void car_copy_clean_body(s32, Node *, Model *);

void car_prepare_dentable_body(s32 arg0) {
    Model *m;
    Car *car;
    Node *n, *cur;
    s32 i, j, hit, k, q, id;
    u8 found;

    sys_fill_memory(&D_8007A150[arg0], 0, sizeof(Model));
    m = &D_8007A150[arg0];
    car = &D_80078F30[arg0];
    m->cnt = 0;
    if (car->root != 0) {
        m->x228 = 0;
        m->x224 = 0;
        m->x220 = 0;
        m->x21C = 0;
        car_measure_body_part(car->root, m);
        for (n = car->root->child; n != 0; n = cur->next) {
            cur = n;
            if (n->type != 20) {
                for (; n != 0; n = n->child) car_measure_body_part(n, m);
            }
        }
        for (i = 0; i < 15; i++) {
            found = 0;
            if (m->n[i] == 0) {
                for (j = i; j < 14; j++) {
                    if (m->n[j] != 0 || m->n[j + 1] != 0) found = 1;
                    m->a[j] = m->a[j + 1];
                    m->n[j] = m->n[j + 1];
                    m->c[j] = m->c[j + 1];
                    m->h[j] = m->h[j + 1];
                    m->d[j] = m->d[j + 1];
                    m->e[j] = m->e[j + 1];
                }
                if (found) i--;
            }
        }
        car_copy_clean_body(arg0, car->root, m);
                for (k = 0; k < m->cnt; k++) {
            id = m->n[k]->type;
            hit = -1;
            for (q = 0; q <= m->cnt; q++) {
                if (D_8007BF20[arg0][q] == id) {
                    hit = q;
                    q = m->cnt;
                }
            }
            if (hit >= 0) m->c[k] = D_8007A120[arg0][hit];
        }
        
        m->done = 1;
    }
}
