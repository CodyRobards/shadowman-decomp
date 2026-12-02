s32 func_80231D44(f32, f32, s32, void *);
typedef struct Node { struct Node *next; s32 pad; struct Ent *e; } Node;
typedef struct Ent { u8 p0[0xC]; u16 id; u16 key; u8 p10[4]; struct Sub *sub; } Ent;
typedef struct Sub { u8 p0[0xC]; s32 k; } Sub;
typedef struct { u8 p0[0x24]; f32 x; f32 y; s32 z; u8 p30[0x41]; s8 k; } Pl;
extern Node **D_8002D498;
extern Pl *D_8006A4FC;

u16 func_8010BABC(s32 arg0) {
    Node *n;
    Ent *e;
    Sub *s;
    if (D_8002D498 != NULL) {
        n = *D_8002D498;
        if (n != NULL) {
            f32 off = *(f32 *)0x101F64;
            for (;;) {
                e = n->e;
                if (e != NULL && *(s16 *)((u8 *)e + 0x10) == (arg0 & 0xFFFF)) {
                    s = e->sub;
                    if (s->k == D_8006A4FC->k &&
                        func_80231D44(D_8006A4FC->x, D_8006A4FC->y + off, D_8006A4FC->z, (u8 *)s + 0x10) != 0) {
                        return e->id;
                    }
                }
                n = n->next;
                if (n == NULL) break;
            }
        }
    }
    return 0xFFFF;
}
