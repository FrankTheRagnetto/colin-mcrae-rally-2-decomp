/* race_build_time_table_path - Builds the disc file name of a stage's rival time table; nothing calls it, so it looks like a leftover from development. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 v; } Str;
extern Str D_8005BC64, D_8005BC68, D_8005BC6C, D_8005BC70, D_8005BC74, D_8005BC78, D_8005BC7C, D_8005BC80;
extern char D_8005BC84[], D_8005BC8C[], D_8005BC94[], D_8005BCC8[];
u8 track_get_rally(void);
u8 track_get_stage(void);
u8 race_get_difficulty(void);
char *loading_get_ai_folder(void);
void sprintf(char *, char *, ...);
#define BODY { if ((u8)n < 10) sprintf(out, D_8005BC94, loading_get_ai_folder(), full); else sprintf(out, D_8005BCC8, loading_get_ai_folder()); return 1; }

s32 race_build_time_table_path(char *out) {
    char full[8], name[8], num[8];
    u8 n;

    switch (track_get_rally()) {
    case 0: *(Str *)name = D_8005BC64; break;
    case 1: *(Str *)name = D_8005BC68; break;
    case 2: *(Str *)name = D_8005BC6C; break;
    case 3: *(Str *)name = D_8005BC70; break;
    case 4: *(Str *)name = D_8005BC74; break;
    case 5: *(Str *)name = D_8005BC78; break;
    case 6: *(Str *)name = D_8005BC7C; break;
    case 7: *(Str *)name = D_8005BC80; break;
    default: return 0;
    }
    *(Str *)name = D_8005BC7C;
    n = track_get_stage();
    sprintf(num, D_8005BC84, (u8)n + 1);
    sprintf(full, D_8005BC8C, name, num);
    switch (race_get_difficulty()) {
    case 1: goto body;
    case 0: break;
    case 2: break;
    default: return 0;
    }
body: BODY
}
