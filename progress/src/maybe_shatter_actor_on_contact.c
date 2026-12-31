typedef struct { char pad[0x50]; unsigned char b50; char pad2; short h52; } S;
extern S *gEffectContactOwner;
void register_actor_spawn(int, int);
void shatter_actor_into_fragments(void *);
void maybe_shatter_actor_on_contact(int *arg0) {
    S *p = gEffectContactOwner;
    if (p != 0) {
        switch (p->h52) {
        case 4:
            if (p->b50 != 10) return;
        case 10:
            register_actor_spawn(arg0[2], 0);
            shatter_actor_into_fragments(arg0);
        }
    }
}

