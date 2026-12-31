typedef struct {
    u8 pad0[0x44];
    s32 flags44;
    s32 flags48;
    u8 pad4C[0x52];
    s16 teleportRange;
    u8 padA0[0x10];
    f32 savedPositionX;
    f32 savedPositionY;
    u8 padB8[0x54];
    void *motionObject;
} ResetActorNode;
typedef struct {
    u8 pad0[0x184];
    s32 selectedActorEntry;
    void *selectedMotionObject;
} ObjectTypeTableTail;
typedef struct {
    u8 pad0[0x24];
    f32 position[3];
} ActorBodyPosition;
extern ObjectTypeTableTail gObjectTypeTable;
extern ResetActorNode *gActor;
extern ActorBodyPosition *gBody;
void set_current_actor(s32);
void restore_current_actor(void);
void force_play_actor_anim(s32, s32);
void conditionally_activate_actor_flags(ResetActorNode *);

/* Resets the selected actor's placement (behaviour entry called through
   a pointer table, so no direct callers): makes the given actor entry
   current (set_current_actor loads its node from entry+0x6C into
   gActor), records the entry and the actor's motion object (+0x10C,
   the object force_play_actor_anim animates) in the object-type
   table tail at +0x184/+0x188, reloads savedPosition.x/y from the ROM
   float constants at 0x21542C/0x215430, disables teleporting
   (teleportRange = -1), forces animation 5, sets flags48 bit 0x1000,
   runs the conditional flags44 activation helper, sets flags44 bit
   0x10, and zeroes the body position. The entry is passed as an s32
   word, as in the original declaration. */
void reset_selected_actor(s32 actorEntry) {
    set_current_actor(actorEntry);
    gObjectTypeTable.selectedActorEntry = actorEntry;
    gObjectTypeTable.selectedMotionObject = gActor->motionObject;
    gActor->savedPositionX = *(f32 *)0x21542C;
    gActor->savedPositionY = *(f32 *)0x215430;
    gActor->teleportRange = -1;
    force_play_actor_anim(5, 0);
    gActor->flags48 |= 0x1000;
    conditionally_activate_actor_flags(gActor);
    gActor->flags44 |= 0x10;
    gBody->position[0] = 0;
    gBody->position[1] = 0;
    gBody->position[2] = 0;
    restore_current_actor();
}
