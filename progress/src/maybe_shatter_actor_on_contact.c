typedef struct { char pad[0x50]; unsigned char b50; char pad2; short h52; } S;
extern S *gEffectContactOwner;
void register_actor_spawn(int, int);
void shatter_actor_into_fragments(void *);
/**
 * Contact callback: if there is a contact owner (gEffectContactOwner) and its s16 at +0x52 is 10, or
 * is 4 with its byte at +0x50 equal to 10, registers the actor's spawn point (actor word at +8) and
 * shatters the actor into fragments. Otherwise does nothing.
 */
void maybe_shatter_actor_on_contact(int *actor) {
    S *owner = gEffectContactOwner;
    if (owner != 0) {
        switch (owner->h52) {
        case 4:
            if (owner->b50 != 10) return;
        case 10:
            register_actor_spawn(actor[2], 0);
            shatter_actor_into_fragments(actor);
        }
    }
}

