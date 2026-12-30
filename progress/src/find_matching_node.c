typedef struct { char pad[0x10]; f32 a, b, c, d, e, f; char pad2[0x5C-0x28]; } E;
typedef struct { int pad; f32 a, b, c, d, e, f; } A;
extern s32 gZoneTriggerCount;
extern E gZoneTriggers[];

E *find_matching_node(A *arg0) {
    s32 i;
    for (i = 0; i < gZoneTriggerCount; i++) {
        E *p = &gZoneTriggers[i];
        if (p->a == arg0->a && p->b == arg0->b && p->c == arg0->c && p->d == arg0->d && p->e == arg0->e && p->f == arg0->f) {
            return p;
        }
    }
    return 0;
}

