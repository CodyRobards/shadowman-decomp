#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
s32 func_80116D80(void *, void *, s32);
void func_80105CAC(void);
void func_80105D30(void);
void func_80105E18(void);
void func_80105EB0(void);
void func_80105EE8(void *);
void func_80106010(void);
extern char D_8004AECC[];
void func_801060D0(void) {
    void *message;
    for (;;) {
        func_80116D80(D_8004AECC, &message, 1);
        switch ((s32)message) {
        case 1:
            func_80105E18();
            break;
        case 0:
            func_80105EB0();
            break;
        case 2:
            func_80105CAC();
            break;
        case 3:
            func_80105D30();
            break;
        default:
            func_80105EE8(message);
            break;
        }
        func_80106010();
    }
}

