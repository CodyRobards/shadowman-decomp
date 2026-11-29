s32 func_80118570();
extern char D_8004AEB8[];

void func_80105B78(void *arg0, s32 arg1, s32 arg2) {
    unsigned int temp_v0;
    char *g;

    temp_v0 = func_80118570(1);
    ((void **)arg0)[2] = *(void **)((g = D_8004AEB8) + 0x10);
    ((s32 *)arg0)[0] = arg2;
    ((s32 *)arg0)[1] = arg1;
    ((s32 *)arg0)[3] = 0;
    if (*(void **)(g + 0x10) != NULL) {
        ((void **)(*(void **)(g + 0x10)))[3] = arg0;
    }
    *(void **)(g + 0x10) = arg0;
    func_80118570(temp_v0);
}
