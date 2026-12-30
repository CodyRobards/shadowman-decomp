void create_thread(void *, int, int, int);
void func_80117040(int, int);
extern int D_103210;

void func_80103298(void) {
    create_thread(&D_103210, 0x800, 0x74, 1);
    func_80117040(0, 0);
    while (1) {
    }
}

