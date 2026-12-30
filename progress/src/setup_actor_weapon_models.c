extern s32 gObjectTypeTable[];
extern s16 D_8004EC24;
extern s8 D_8004EC82;
extern s8 D_8007AFA4;
extern void *gActor;
s32 apply_weapon_model();
s32 set_current_actor();
s32 restore_current_actor();

/**
 * Make the given actor body current (the argument passes straight to
 * set_current_actor, which also sets gActor from the body), save the
 * body and the actor's +0x10C object into object-table slots
 * 0x20/0x21, and rewrite the actor flags at +0x44 in stages (set
 * 0x22008/clear 0x80, set 0x10010/clear bit 1, set bit 25/clear bit 7,
 * clear bit 2, then set bit 0x10). Resets D_8004EC24 (-1),
 * D_8004EC82 and D_8007AFA4 (0), applies weapon models 0x2F and 0x1F,
 * and restores the previously current actor. Sibling of
 * setup_actor_weapon_and_animation, without its animation steps.
 */
void setup_actor_weapon_models(s32 actorBody) {
    s32 savedFlags;
    set_current_actor();
    gObjectTypeTable[0x20] = actorBody;
    gObjectTypeTable[0x21] = *(s32 *)((s8 *)gActor + 0x10C);
    *(s32 *)((s8 *)gActor + 0x44) = (*(s32 *)((s8 *)gActor + 0x44) | 0x22008) & ~0x80;
    *(s32 *)((s8 *)gActor + 0x44) = (*(s32 *)((s8 *)gActor + 0x44) | 0x10010) & ~2;
    *(s32 *)((s8 *)gActor + 0x44) = (*(s32 *)((s8 *)gActor + 0x44) | 0x02000000) & 0xF7FFFFFF;
    *(s32 *)((s8 *)gActor + 0x44) = *(s32 *)((s8 *)gActor + 0x44) & ~4;
    D_8004EC24 = -1;
    D_8004EC82 = 0;
    savedFlags = *(s32 *)((s8 *)gActor + 0x44);
    D_8007AFA4 = 0;
    *(s32 *)((s8 *)gActor + 0x44) = savedFlags | 0x10;
    apply_weapon_model(0x2F, gActor);
    apply_weapon_model(0x1F);
    restore_current_actor();
}
