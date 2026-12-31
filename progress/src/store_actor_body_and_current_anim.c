/* Tail of gObjectTypeTable as this helper writes it: the body pointer at
 * +0x170 and the current actor's current-animation word (gActor+0x10C,
 * the word set_state_if_anim_done reads as the running animation) at
 * +0x174. The init_actor_object* helpers record the same pair into the
 * slots they use (e.g. +0x6C/+0x70 in init_actor_object5). */
typedef struct {
    unsigned char pad0[0x170];
    s32 body;
    s32 currentAnim;
} ObjectTypeTableTail87440;

/* Current actor (gActor) as far as this helper reads it: the
 * current-animation word at +0x10C. */
typedef struct {
    u8 pad00[0x10C];
    s32 currentAnim;
} StoreAnimActor87440;

extern ObjectTypeTableTail87440 gObjectTypeTable;
extern void set_current_actor();
extern void restore_current_actor();
extern void *gActor;

/**
 * Record an actor body and its current animation in the object table.
 *
 * Makes the actor belonging to `body` current (body arrives in $a0 and
 * is forwarded untouched to set_current_actor(), as in the neighbouring
 * init_actor_object* helpers), saves body into gObjectTypeTable+0x170
 * and that actor's current-animation word (gActor+0x10C) into
 * gObjectTypeTable+0x174, then restores the previously current actor.
 * The animation word is stored as a plain s32, matching the neighbouring
 * helpers' unk10C field.
 */
void store_actor_body_and_current_anim(s32 body) {
    set_current_actor();
    gObjectTypeTable.body = body;
    gObjectTypeTable.currentAnim = ((StoreAnimActor87440 *)gActor)->currentAnim;
    restore_current_actor();
}
