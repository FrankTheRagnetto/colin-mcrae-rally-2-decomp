/* pilots.c — part of pages.c: who drives. One page with every driver of the card and "add new"; a new driver is one
 * name, typed once. No guests, no birthday, no memory card window: what they did, always.c does on its own. */
typedef struct { u8 name[4]; u32 bits; u32 more; } Entry;
extern Entry D_8004FC94[2][15];              /* the drivers on the card */
extern s32 D_8004FDFC[2];
extern Menu D_800A01AC, D_8009B92C, D_800A071C, D_8009BCCC;      /* choose a driver; Drivers in the main menu; a name; a driver's page */
extern s8 D_80098834;                        /* a new driver is being made */
extern u8 D_8009B588;                        /* players still to choose */
extern s8 D_8009AF45;
extern u8 D_8009AAA0[], D_8009ABF0[];
extern u8 D_800987B4[], D_800987C0[], D_800987CC[];      /* the letters to choose from */
extern u8 D_8005B1EC[], D_8005B210[];
extern Rect D_8009AA90;
extern struct { u32 low : 18, slot : 4, high : 10; u8 p[0x2C]; } D_8004E050[];
u8 func_8001CAC8(void); u8 func_8001CAE0(void);
void func_80080CC0(Menu *, u8); void func_800828C4(Menu *, u8); void func_80084180(Menu *, u8);
s32 func_80063120(s32); u8 func_80064554(s32, s32); u8 func_8006251C(s32, s32, s32);
void func_800632D4(s32, s32); void func_800638E0(s32); void func_800618A0(u8, u8); void func_80064394(s32);
void func_80061738(u8, const u8 *); void func_80061D14(const void *, u8 *);
void func_80046F58(void *, void *); void func_80047234(void *);
void func_8008596C(s32); u8 func_8008595C(void); void func_800859A4(void *); void *func_80085994(void);
u8 func_8007FAC0(void); void func_8007FA78(const u8 *);
void *func_80089F0C(void); void *func_80089F3C(void); void *func_8008C768(void); void *func_8008C774(void); void *func_8008C780(void);
s32 func_8003F210(const void *file, s32 card, void *to, s32 at, s32 size);
u8 *func_800342C0(u8 *, const u8 *); s32 func_800341D0(const u8 *); void func_800262DC(u8 *);
s32 func_80019CAC(s32 font, const void *text); s32 func_8001C32C(s32 font, const void *text);
void func_80066740(const Rect *, const void *colour); s32 func_80034280(void);
void func_8006882C(Menu *, s32, s32); void func_800676D0(Menu *, const void *, s32, s32, s32, s32);

static void rec_back(void);
static s32 people;                           /* drivers on the card */
static u32 head[32];

static void file_name(u8 *to, const void *who) {
    static const u8 start[] = "BASLUS-01222";
    s32 i;
    for (i = 0; i < 12; i++) to[i] = start[i];
    func_80061D14(who, to + 12);
}
static void files(void) {
    s32 i;
    for (i = 0; i < 4; i++) file_name(driver_file[i], D_8004E354[i].name);
}

/* who is on the card; a driver from before gives the longer of the two names he had */
static void people_read(void) {
    u8 file[24];
    s32 i;
    func_80063120(0);
    people = D_8004FDFC[0];
    for (i = 0; i < people; i++) {
        Entry *e = &D_8004FC94[0][i];
        if (name_find(e->name)) continue;
        file_name(file, e);
        if (func_8003F210(file, 0, head, 0, 0x80) == 0) name_set(e->name, (u8 *)head + 0x1C);
        else name_set(e->name, e->name);
        D_8004925D = 1;
    }
}

static void fill(Menu *m) {
    s32 i;
    people_read();
    for (i = 0; i < m->lines; i++) {
        m->line[i].text = i == people ? (u8 *)"Add New" : D_8004FC94[0][i].name;
        if (i <= people) m->line[i].flags |= 3; else m->line[i].flags &= ~3;
    }
    if (m->at > people) m->at = people;
}

/* The drivers' files are read as soon as the page is open, in the background, the bright one first: choosing takes no time.
 * They are read again at every opening, and after any of them is written: a copy never stands in for a newer card. */
#define BOOK_SIZE 0x680
static u8 *books, book_is[15], book_file[24];        /* 0 to read, 1 here, 2 cannot be read */
static s8 book_at = -1;
static s32 books_gone(void) {
    if (book_at >= 0) flush();
    func_80027300(books);
    books = 0; book_at = -1; reading = 0;
    return 1;
}
static void books_again(void) {
    s32 i;
    if (book_at >= 0) flush();
    for (i = 0; i < 15; i++) book_is[i] = 0;
    book_at = -1; reading = 0; books_old = 0;
}
static void books_on(void) {                 /* at every picture */
    s32 i;
    if (!books) return;
    if (books_old) books_again();
    if (book_at >= 0) {
        if (reading == 1) return;
        book_is[book_at] = reading == 2 ? 1 : 2;
        book_at = -1; reading = 0;
    }
    i = D_800A01AC.at;
    if (i >= people || book_is[i]) for (i = 0; i < people && book_is[i]; i++) ;
    if (i >= people) {
        if (!book_is[14]) { book_is[14] = 1; D_8004925D = 1; }       /* memory and card brought together: a saved moment may have woken up here */
        return;
    }
    file_name(book_file, &D_8004FC94[0][i]);
    book_at = i;
    reading_file = book_file; reading_to = books + i * BOOK_SIZE; reading = 1;
}
static s32 book_read(const u8 *file, void *to, s32 size) {
    u8 name[24];
    s32 i, k;
    if (!books || size != 0x64C) return 0;
    for (i = 0; i < people && i < 14; i++) {
        file_name(name, &D_8004FC94[0][i]);
        for (k = 0; name[k] && name[k] == file[k]; k++) ;
        if (name[k] != file[k]) continue;
        if (book_at == i) flush();
        books_on();
        if (book_is[i] != 1) return 0;
        func_80019B4C(to, books + i * BOOK_SIZE, size);
        return 1;
    }
    return 0;
}
static void open_books(void) {
    if (!books) { func_8003408C(books_gone, 0); books = func_80026D20(14 * BOOK_SIZE); }
    books_again();
}

static void open_choice(Menu *m, u8 back) {
    s8 at = m->at;
    func_80080CC0(m, back);
    m->at = at;
    fill(m);
    open_books();
    while (m->at < people && func_80064554(0, m->at)) m->at++;       /* the second player starts from a driver nobody took */
}
static void open_manage(Menu *m, u8 back) { s8 at = m->at; func_800828C4(m, back); m->at = at; fill(m); open_books(); }

static void *next_page(void) {               /* after the driver: the cars, or what this kind of race has */
    switch (func_8001CAE0()) {
    case 4: return func_80089F3C();
    case 5: return func_8008C768();
    case 6: return func_8008C774();
    case 7: return func_8008C780();
    }
    return func_80089F0C();
}

static void add_new(Menu *m, s32 player, void *then) {
    if (people >= 14) { func_80047304(4); return; }      /* the card is full */
    D_80098834 = 1;
    func_8008596C(player);
    func_800632D4(player, -1);
    func_800638E0(player);
    func_800618A0(player, 0);
    func_800859A4(then);
    if (m == &D_8009B92C) func_8007FA78(func_80034044(0xB));
    else { func_800264A0(D_80054B6C, func_80034044(0xC5), player + 1); func_8007FA78(D_80054B6C); }
    D_8009B588--;
    func_80046F58(&D_800A071C, m);
    if (then != m) func_80046F58(then, m);
    func_80047234(&D_800A071C);
}

static void choose(Menu *m) {
    s32 player = func_8001CAC8() - D_8009B588;
    void *next = next_page();
    if (m->at == people) { add_new(m, player, next); return; }
    if (func_80064554(0, m->at) || !func_8006251C(0, player, m->at)) { func_80047304(4); return; }
    func_800618A0(player, 0);
    files();
    rec_back();
    D_8009B588--;
    func_80046F58(next, m);
    func_80047234(next);
}

static void manage(Menu *m) {
    if (m->at == people) { add_new(m, 0, m); return; }
    func_8008596C(0);
    func_800632D4(0, -1);
    func_800638E0(0);
    func_800618A0(0, 0);
    if (func_8006251C(0, 0, m->at)) { files(); rec_back(); func_80047234(&D_8009BCCC); }
    else func_80047304(4);
}

/* the name is typed: his three letters are the first of it, changed if somebody has them already. -> the page to open */
void *name_done(void) {
    s32 p = func_8008595C(), i, k;
    u8 *name = (u8 *)&D_8004E354[D_8004E050[p].slot] + 0x1C;
    u8 key[4];
    for (i = 0; i < people; i++) {           /* the same name twice: no */
        Name *n = name_find(D_8004FC94[0][i].name);
        for (k = 0; n && n->name[k] == name[k]; k++) if (!name[k]) { func_80047304(4); D_80098834 = 1; return &D_800A071C; }
    }
    key[0] = name[0]; key[1] = name[1]; key[2] = name[1] ? name[2] : 0; key[3] = 0;
    for (i = 0; name_find(key); i++) { key[2] = 'a' + i % 26; if (i >= 26) key[1] = 'a' + i / 26 - 1; }
    func_80061738(p, key);
    name_set(key, name);
    D_8004925D = 1;
    files();
    D_80098834 = 0;
    if (func_8007FAC0()) { func_800618A0(p, 0); func_80064394(p); }
    return func_80085994();
}

/* ---- what the pages look like ---- */
static s32 held(const u8 *key) {
    s32 i, n = 0;
    for (i = 0; i < TRACKS * CARS; i++) if (is_best(i) && key_same(RECS->r[0][i].name, key)) n++;
    return n;
}
static Laps *driven(const u8 *key, s32 *all) {
    s32 i, c;
    *all = 0;
    for (i = 0; i < DRIVERS; i++) if (key_same(RECS->laps[i].name, key)) {
        for (c = 0; c < CARS; c++) *all += RECS->laps[i].car[c];
        return &RECS->laps[i];
    }
    return 0;
}
static const u8 *row_name(s32 i) {
    Name *n;
    if (i == people) return (const u8 *)"add new";
    n = name_find(D_8004FC94[0][i].name);
    return n ? n->name : D_8004FC94[0][i].name;
}
static void heading(Menu *m) {
    static const u8 mode[8][2] = { {0xD0, 0xC}, {0xD0, 0xD}, {0xD0, 0xF}, {0xD0, 0x10}, {0xD0, 0xE}, {0x94, 0xC}, {0x94, 0xCB}, {0x94, 0x10} };
    s32 at = X(24), high = Y(46) + 6, k = func_8001CAE0() & 7;
    func_800682A8();
    if (m == &D_800A01AC) {
        at = func_80067FD0(at, high, D_80091978, 0, func_80034044(mode[k][0]));
        at = func_80067FD0(at, high, D_80091978, 0, func_80034044(mode[k][1]));
        func_800264A0(D_80054B6C, func_80034044(0xC5), func_8001CAC8() - D_8009B588 + 1);
        at = func_80067FD0(at, high, D_80091978, 0, D_80054B6C);
    }
    func_80067FD0(at, high, D_80091974, 1, func_80034044(m == &D_800A01AC ? 0x21 : 0xB));
}
static void box(s32 x, s32 at, s32 w, s32 h, void *colour, s32 see) {
    Rect r;
    r.x = x; r.y = at; r.w = w; r.h = h;
    func_80036394(D_80049A00->list, &r, colour, see);
}

static void as_strip(Menu *m) {              /* the names run along the bottom, as the cars do */
    static s32 slide, was;
    s32 i = m->at, x, w, laps, high = Y(384) + Y(32) - 6, gap = X(20);
    const u8 *key = D_8004FC94[0][i].name;
    if (was != i) { w = func_80019CAC(2, row_name(was < i ? was : i)) + gap; slide += was < i ? w : -w; was = i; }
    slide -= slide / 5; if (slide * slide < 25) slide = 0;
    for (i = m->at, x = X(102) + slide; x < D_80049A00->w; i = i == people ? 0 : i + 1) {
        w = func_80019CAC(2, row_name(i));
        func_80019DF0(2, row_name(i), x, high, x == X(102) + slide ? D_80091974 : D_80091978, 0x11);
        box(x + w + gap / 2, Y(384) - 6, 2, Y(45), x == X(102) + slide ? D_80091974 : D_80091978, 0);
        x += w + gap;
    }
    for (i = m->at, x = X(102) + slide; x > 0;) {
        i = i ? i - 1 : people;
        x -= func_80019CAC(2, row_name(i)) + gap;
        func_80019DF0(2, row_name(i), x, high, D_80091978, 0x11);
        box(x + func_80019CAC(2, row_name(i)) + gap / 2, Y(384) - 6, 2, Y(45), i == (m->at ? m->at - 1 : people) ? D_80091974 : D_80091978, 0);
    }
    if (m->at < people) {
        static const u8 what[4][16] = { "Records", "Laps", "Favorite Car", "Favorite Map" };
        Laps *l = driven(key, &laps);
        box(X(99), Y(130), X(440), 2, D_80091978, 0);
        for (i = 0; i < 4; i++) {
            y = Y(158) + i * Y(40);
            func_80019DF0(1, what[i], X(112), y, D_80091978, 0x11);
            if (i < 2) { func_800264A0(D_80054B6C, "%d", i ? laps : held(key)); func_80019DF0(1, D_80054B6C, X(300), y, D_80091974, 0x11); }
            else func_80019DF0(1, !laps ? (const u8 *)"-" : i == 2 ? func_8001BFD8(favorite(l->car)) : func_80034044(D_8005B3D4[most(l->track, TRACKS)] + 0x27), X(300), y, D_80091974, 0x11);
            box(X(99), Y(130) + (i + 1) * Y(40), X(440), 2, D_80091984, 0);
        }
    }
}

static void draw_people(Menu *m) {
    heading(m);
    as_strip(m);
    func_80068620(func_80034044(0xE2), 1);
}

/* the letters, as the game's page of the three: up to ten, big, in the middle */
static void draw_name(Menu *m) {
    const u8 *letters[3] = { D_800987B4, D_800987C0, D_800987CC };
    const u8 *name = (u8 *)&D_8004E354[D_8004E050[func_8008595C()].slot] + 0x1C;
    s32 n = func_800341D0(name), i, j, font;
    u8 one[2];
    s32 at;
    func_800682A8();
    at = func_80067FD0(X(24), Y(46) + 6, D_80091978, 0, D_8009AAA0);
    func_80067FD0(at, Y(46) + 6, D_80091974, 1, (const u8 *)"New Driver");
    one[1] = 0;
    for (i = 0; i < 3; i++) for (j = 0; j < 10; j++) {
        const u8 *t = one;
        void *c = i == m->at && j == ((u8 *)&m->line[i])[0xB] ? D_80091974 : D_80091978;
        one[0] = letters[i][j];
        font = 2;
        if (one[0] == '<' || one[0] == '_') { font = 1; t = func_80034044(one[0] == '<' ? 0x128 : 0x129); }
        if (one[0] == ' ') {
            Rect r;
            r.x = X(640) * (j + 2) / 14; r.h = func_8001C32C(2, D_8005B1EC) / 2;
            r.y = Y(480) * (i + 4) / 8 - r.h; r.w = X(640) / 14;
            func_80066740(&r, c);
        }
        func_80019DF0(font, t, X(640) * (j + 2) / 14 + X(640) / 28, Y(480) * (i + 4) / 8, c, 0x12);
    }
    for (i = 0; i < LONGEST; i++) {
        s32 x = X(320) + X(44) * (2 * i - LONGEST + 1) / 2;
        if (i < n) { one[0] = name[i]; func_80019DF0(2, one, x, Y(120), D_80091974, 0x12); }
        box(x - X(17), Y(130), X(34), 2, i == n ? D_80091974 : D_80091984, 0);
    }
    func_80068620(func_80034044(0xE2), 1);
}

static void list_page(Menu *m, s32 title, Menu *up, void *enter, void *pick, void *strip) {
    s32 i;
    func_80046734((Menu *)m, 0, title, 0, up, 0, 1, 0, 0);      /* the last 0: left and right */
    for (i = 0; i < 15; i++) func_80046B24(m, 0, -1, pick, -1);
    func_800470E4(m, enter, strip, draw_people, func_80084180);
    func_800470FC(m, 0);
}
extern u8 D_8009B75C[];                      /* the main menu */
void choice_page(void) { list_page(&D_800A01AC, 0x21, 0, open_choice, choose, 0); }
void drivers_page(void) { list_page(&D_8009B92C, 0xB, (Menu *)D_8009B75C, open_manage, manage, 0); }
void func_800886DC(void);
void name_page(void) { func_800886DC(); *(void **)((u8 *)&D_800A071C + 0x1BC) = draw_name; }

/* ---- the game's own pages of records, and the choice of a stage: every text they write passes here. Their columns were
 * made for three letters: the names get room for ten, what stands beside them moves away. ---- */
typedef void Write(s32 font, const void *text, s32 x, s32 y, const void *colour, s32 align);
void column(s32 font, const void *text, s32 x, s32 y, const void *colour, s32 align) {
    static const s16 moved[6][2] = { {100, 50}, {150, 130}, {140, 130}, {130, 92}, {210, 212}, {345, 352} };
    s32 i;
    if (align == 0x12) { for (i = 0; i < 6; i++) if (x == X(moved[i][0])) { x = X(moved[i][1]); break; } }
    else if (x == X(415) + X(58)) x = X(415) + X(122);       /* the time after a name */
    ((Write *)func_80019DF0)(font, text, x, y, colour, align);
}

/* The other way round of rec_sync(): a card taken while it was being written, or one put together from two, can have a
 * time only in our table. The game's own track record and the loaded drivers' best laps get it back. */
static void rec_back(void) {
    GameRec *g = func_8001CB90()->lap;
    s32 t, c, d;
    rec_sync();                              /* first the other way: a driver's own time may be nowhere else */
    for (t = 0; t < TRACKS; t++) for (c = 0; c < CARS; c++) {
        CarRec *r = &RECS->r[t][c];
        if (!r->time) continue;
        if (r->time < g[t].time) {
            for (d = 0; d < 3; d++) g[t].name[d] = r->name[d];
            g[t].name[3] = 0; g[t].car = c; g[t].automatic = r->automatic; g[t].time = r->time;
            D_8004925D = 1;
        }
        for (d = 0; d < 4; d++) {
            OwnRec *o = &D_8004E354[d].book.lap[t];
            if (!key_same(D_8004E354[d].name, r->name) || (o->set && o->time <= r->time)) continue;
            o->car = c; o->automatic = r->automatic; o->set = 1; o->time = r->time;
            D_8004E350[d] = 1;
        }
    }
}

/* ---- the game's memory card windows, now silent ---- */
u8 load_file(const void *file, s32 card, void *to, s32 at, s32 size, s32 pad, s32 (*good)(void *), const void *text) {
    if (book_read(file, to, size)) return !good || good(to);
    flush();
    return func_8003F210(file, 0, to, at, size) == 0 && (!good || good(to));
}
void after_race(void) {                      /* 8006423C: whoever gained something is saved */
    s32 i;
    files();
    for (i = 0; i < 4; i++) {
        u8 *p = (u8 *)&D_8004E354[i];
        if (p[0x18] | p[0x19] | p[0x1A]) { D_8004E350[i] = 1; p[0x18] = p[0x19] = p[0x1A] = 0; }
    }
}
void save_driver(s32 player) { if (D_8004E050[player].slot != 15) D_8004E350[D_8004E050[player].slot] = 1; }
void save_settings(void) { D_8004925D = 1; }
