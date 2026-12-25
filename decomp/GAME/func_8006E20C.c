/* text_load_race_texts - Loads the file with all the words shown in the race, in the chosen language, and gets its lines ready to use. */

typedef unsigned char u8;
typedef int s32;
typedef struct 
{
  s32 n[5];
} Names;
extern u8 D_80054B6C[];
extern Names D_8005B0EC;
extern u8 D_8005B100[];
extern s32 D_800D6BEC;
s32 loading_get_texts_folder(void);
s32 text_get_language(void);
s32 cd_load_file(u8 *);
s32 text_free_race_texts(void);
inline static s32 go(s32 *p)
{
  if ((*p) == 0)
    return 0;
  text_build_line_table(1, 0xDC, p);
  sys_register_cleanup(text_free_race_texts, 0);
  return 1;
}

int sprintf();
s32 text_load_race_texts(void)
{
  Names names = D_8005B0EC;
  s32 a;
  u8 *new_var;
  s32 *new_var2;
  a = loading_get_texts_folder();
  sprintf(D_80054B6C, D_8005B100, a, names.n[text_get_language() & 0xFF]);
  new_var2 = &D_800D6BEC;
  new_var = D_80054B6C;
  D_800D6BEC = cd_load_file(new_var);
  return go(new_var2);
}
