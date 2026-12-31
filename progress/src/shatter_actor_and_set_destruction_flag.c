typedef struct { char pad[0x71]; s8 soundGroup; } ShatterObj;
typedef struct { char pad[8]; ShatterObj *obj; } ShatterActorEntry;
void set_flag(s32);
void shatter_actor_into_fragments(void *);

/**
 * Shatters the actor into fragments, as shatter_actor_into_fragments
 * does, first recording the destruction in a global flag when the
 * actor's sound-group byte (obj+0x71, the value the shatter routine
 * loads into gSoundGroupIndex for its sounds) is 1 (flag 0x9B) or
 * 9 (flag 0x9C).
 */
void shatter_actor_and_set_destruction_flag(ShatterActorEntry *arg0) {
    s8 soundGroup = arg0->obj->soundGroup;
    if (soundGroup == 1) {
        set_flag(0x9B);
    } else if (soundGroup == 9) {
        set_flag(0x9C);
    }
    shatter_actor_into_fragments(arg0);
}
