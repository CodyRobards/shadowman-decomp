#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
/* identical to func_80110C1C (matched), with its names changed by decompdecomp */
typedef struct { char p[0x14]; int n; int max; int **s; } M;
int func_80112280(void *arg0, int arg1, void *arg2) {
    M *m = (M *)arg0;
    int **q = m->s;
    switch (arg1) {
    case 2:
        q[m->n++] = (int *)arg2;
        break;
    default:
        break;
    }
    return 0;
}
