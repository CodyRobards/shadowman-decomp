void create_thread(void *, int, int, int);
void set_thread_priority(int, int);
extern int D_103210;

void func_80103298(void) {
    create_thread(&D_103210, 0x800, 0x74, 1);
    set_thread_priority(0, 0);
    while (1) {
    }
}

