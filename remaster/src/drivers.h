/* drivers.h — drivers with one real name. The game knows a driver by three letters (its key: in every record, in the
 * name of his file on the card); the name people read is ours, up to 10 letters, in a table next to the records: in
 * the memory card it sits in the empty part of the settings file's header (+0x100), which older discs never touch. */
#pragma once
#include "records.h"
#define LONGEST 10
#define NAMED 18
typedef struct { u8 key[3]; u8 name[LONGEST + 1]; } Name;
typedef struct { u32 sum; Name n[NAMED]; } Names;                    /* 0x100 bytes */
#define NAMES ((Names *)0x801FF400)
#define CARD_NAMES 0x100

extern u8 D_8004E350[4];                     /* a driver's file has changed */
extern u8 D_8004925D;                        /* the settings file has changed */

Name *name_find(const u8 *key);              /* 0 = no such driver */
void name_set(const u8 *key, const u8 *name);
u32 names_sum(const Names *);
s32 key_same(const u8 *a, const u8 *b);
extern u8 driver_file[4][24];                /* the file of each driver in memory: made by the menus, used in a race too */
extern u8 always_on;                         /* always.c is in memory */
u32 records_sum(const CarRecs *);
void flush(void);                            /* wait until everything is on the card */
void saver(void);                            /* once a picture */
typedef struct { u8 at[4]; s32 size; u8 name[16]; } File;             /* a file of the disc: minutes, seconds, sectors; bytes */
extern u8 reading, books_old;                 /* src/always.c reads a driver's file: 1 asked, 2 done, 3 not */
extern const u8 *reading_file;
extern void *reading_to;
