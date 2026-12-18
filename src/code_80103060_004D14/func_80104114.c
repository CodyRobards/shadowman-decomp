#include "common.h"

int func_80104114(void **arg0) {
    void **p = arg0;
    int n = 0;
    if (p != NULL) {
        do {
            p = (void **)*p;
            n++;
        } while (p != NULL);
    }
    return n;
}
