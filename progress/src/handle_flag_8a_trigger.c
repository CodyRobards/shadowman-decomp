typedef struct { s32 a; s32 b; void *c; } A;
typedef struct { s32 t; u8 pad[0x10]; u8 f; } B;
typedef struct { u8 pad[0x6C]; B *p; } C;
typedef struct { u8 pad[8]; C *c; } D;
extern struct { u8 pad[0x20]; s32 x; } *gObjectListHeads;
extern D *find_list_node_by_key_and_id(s32, s32, s32);
extern void set_flag(s32);
extern void set_object_spawn_arg(C *, s32);

void *handle_flag_8a_trigger(A *arg0) {
    D *d;
    C *c;
    B *p;
    set_flag(arg0->b);
    if (arg0->b == 0x8A) {
        d = find_list_node_by_key_and_id(gObjectListHeads->x, 2, 0xF7);
        if (d != NULL) {
            c = d->c;
            p = c->p;
            p->f = 1;
            p->t = 6;
            set_object_spawn_arg(c, 1);
        }
    }
    return &arg0->c;
}

