#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
void func_80229588(void);
void func_8022954C(void *arg0) {
    void (*fn)(void) = *(void (**)(void))(*(char **)((char *)arg0 + 0x28) + 0x24);
    if (fn != 0) {
        fn();
    } else {
        func_80229588();
    }
}

