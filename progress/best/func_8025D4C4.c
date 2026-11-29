typedef struct N { struct N *next; } N;
void func_8025BF58(N *);
extern s32 D_80052770[];
extern N **D_80074BA4;
extern N **D_80074BA8;

void func_8025D4C4(void) {
    N *n;
    N *n_gc;
    N **t;
    if (D_80052770[1] != 0) {
        do {
            do {
                n = (N *)D_80074BA4;
                n_gc = n->next;
                if (n_gc != 0) {
                    n = n_gc;
                    if (n->next != 0) {
                        n_gc = n;
                        do {
                            n = n_gc->next;
                            func_8025BF58(n_gc);
                            n_gc = n;
                        } while (n->next != 0);
                    }
                }
                t = D_80074BA4;
                D_80074BA4 = D_80074BA8;
            } while (0);
            D_80074BA8 = t;
        } while (0);
    }
}
