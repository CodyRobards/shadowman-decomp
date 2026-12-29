typedef struct { char *p; int v; } E;
extern E gSavedShades[];
extern u32 gSavedShadeCount;
void func_80237708(void) {
    E *e = gSavedShades;
    u32 i;
    for (i = 0; i < gSavedShadeCount; i++) {
        e->p[3] = 0;
        ((E *)e->p)->v = e->v;
        e++;
    }
}

