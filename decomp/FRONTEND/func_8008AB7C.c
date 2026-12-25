/* menu_open_arcade_difficulty - When the arcade difficulty page opens, unlocks the third level only if it has been earned or a secret name opens it, and puts the cursor on the level last used. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 q[6]; s8 a, b; u8 r[0x34]; u32 f:16,g:1,h:15; } S; u32 *save_get_unlock_progress(); u8 save_is_secret_name_active(); s32 race_get_difficulty();
void menu_open_arcade_difficulty(S *p) { 
 if (((*save_get_unlock_progress() >> 1) & 1) || save_is_secret_name_active(0xD)) p->g=1; else p->g=0;
 p->b = race_get_difficulty(); if (p->b >= p->a) p->b = p->a - 1; }
