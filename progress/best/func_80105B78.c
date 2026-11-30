s32 func_80118570();
extern char D_8004AEB8[];
void func_80105B78(void *arg0, s32 arg1, s32 arg2) {
    unsigned int temp_v0;
    char *g;
    void *head;
    temp_v0 = func_80118570(1);
    g = D_8004AEB8;
    head = *(void **)(g + 0x10);
    ((s32 *)arg0)[0] = arg2;
    ((s32 *)arg0)[1] = arg1;
    ((void **)arg0)[2] = head;
    ((s32 *)arg0)[3] = 0;
    head = *(void **)(g + 0x10);
    if (head != 0) {
        ((void **)head)[3] = arg0;
    }
    *(void **)(g + 0x10) = arg0;
    func_80118570(temp_v0);
}
