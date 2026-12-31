extern u8 gObjectTypeTable[];
extern s8 D_8007AFE2;
extern u8 *gActor;
extern u8 *gBody;
extern s16 gAreaEntrySlotIds;
extern s8 gAreaEntrySlotClaimedFlags;
void set_current_actor(void);
void restore_current_actor(void);
void force_play_actor_anim(s32, s32, s32);
void apply_weapon_model(s32);

/**
 * Makes the given actor current, saves its body and motion object into the object-type table, zeroes
 * the body position, plays animation 0x16, sets the actor flags, clears the pending-action globals
 * (gAreaEntrySlotIds/gAreaEntrySlotClaimedFlags), applies weapon models 0x2D and 0x2C, then restores the previously current
 * actor.
 */
void setup_actor_weapon_and_animation(s32 actorBody) {
    u8 *objectTypeTable;
    s32 motionObject;

    set_current_actor();
    objectTypeTable = gObjectTypeTable;
    *(s32 *)(objectTypeTable + 0x120) = actorBody;
    motionObject = *(s32 *)(gActor + 0x10C);
    D_8007AFE2 = 0;
    *(s32 *)(objectTypeTable + 0x124) = motionObject;
    *(s32 *)(gBody + 0x24) = 0;
    *(s32 *)(gBody + 0x28) = 0;
    *(s32 *)(gBody + 0x2C) = 0;
    force_play_actor_anim(0x16, 0, motionObject);
    *(s32 *)(gActor + 0x44) = ((*(s32 *)(gActor + 0x44) | 0x22008) & ~0x80 | 0x10010) & ~2 | 0x2000000;
    *(s32 *)(gActor + 0x44) &= 0xF7FFFFFF;
    gAreaEntrySlotIds = -1;
    gAreaEntrySlotClaimedFlags = 0;
    apply_weapon_model(0x2D);
    apply_weapon_model(0x2C);
    restore_current_actor();
}

