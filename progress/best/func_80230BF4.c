typedef struct { u16 id; s16 x; s32 key; } Ent;
extern Ent *D_80059890;
extern u32 D_8005989C;

void func_80230BF4(s32 arg0) {
    u32 i;
    for (i = 0; i < D_8005989C; i++) {
        Ent *e = &D_80059890[i];
        if (e->key != arg0) {
            continue;
        }
        {
            u32 id = e->id;
            i = 0;
            do { if (D_8005989C != 0) {
                Ent *p = D_80059890;
                
                do {
                    i++;
                    if (p->id == (id & 0xFFFF)) {
                        p->id = 0xFFFF;
                        p->x = 0;
                    }
                    p++;
                } while (i < D_8005989C);
            }
            return; } while (0);
        }
    }
}
