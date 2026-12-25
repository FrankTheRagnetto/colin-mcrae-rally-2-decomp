/* menu_draw_page - Draws a menu page by calling the page's own drawing routine. */
typedef unsigned char u8;
typedef struct Obj { u8 pad[0x1BC]; void (*cb)(struct Obj *); } Obj;

void menu_draw_page(Obj *arg0) {
    if (arg0 != 0) {
        if (arg0->cb != 0) {
            arg0->cb(arg0);
        }
    }
}
