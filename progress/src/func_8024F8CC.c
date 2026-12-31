typedef struct { char pad[0x71]; s8 k; } E_;
typedef struct { char pad[8]; E_ *e; } O_;
void set_flag(s32);
void shatter_actor_into_fragments(void *);

void func_8024F8CC(O_ *arg0) {
    s8 k = arg0->e->k;
    if (k == 1) {
        set_flag(0x9B);
    } else if (k == 9) {
        set_flag(0x9C);
    }
    shatter_actor_into_fragments(arg0);
}

