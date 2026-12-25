/* UserFuncExecute - Sony library function (LIBMCRD). */
typedef int s32;
extern s32 D_8004BBA0;
extern s32 D_8005A92C[][4];
extern s32 (*D_8005A96C[])(s32 *);

void UserFuncExecute(void) {
    if (D_8004BBA0 >= 0 && D_8005A96C[D_8004BBA0](D_8005A92C[D_8004BBA0]) != 0) {
        D_8004BBA0--;
    }
}
