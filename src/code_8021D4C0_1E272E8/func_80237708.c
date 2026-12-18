#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct { char *p; int v; } E;
extern E D_80061A20[];
extern u32 D_80069720;
void func_80237708(void) {
    E *e = D_80061A20;
    u32 i;
    for (i = 0; i < D_80069720; i++) {
        e->p[3] = 0;
        ((E *)e->p)->v = e->v;
        e++;
    }
}

