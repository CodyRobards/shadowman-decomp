typedef struct ActivateBodySubObj { u8 pad00[0xC]; s16 fieldC; s16 fieldE; s16 field10; } ActivateBodySubObj;
typedef struct ActivateBodyObject { u8 pad00[0x64]; ActivateBodySubObj *subObj; u8 pad68[0x88 - 0x68]; void *teamNode; } ActivateBodyObject;
typedef struct ActivateBodyActor { u8 pad00[0x9A]; s16 subState; } ActivateBodyActor;
extern struct { u8 pad00[0x10C]; void *currentBodyObject; void *currentMotionState; } gObjectTypeTable;
extern char *gActor;
extern ActivateBodyActor *gCurrentBodyActor;
extern ActivateBodyObject *gCurrentBodyObject;
extern s32 D_8007B0B8;
s32 flag_is_set();
void set_current_actor(void *);
void restore_current_actor();
void move_node_to_team_list();

/**
 * Makes bodyObject the current body/actor pair: switches gBody/gActor to
 * it (restoring the previous pair on exit), publishes the body object and
 * its actor's motion-state pointer (+0x10C) at gObjectTypeTable+0x10C/+0x110,
 * and resets the actor's sub-state (+0x9A) to 0. If both flags 0x6E and
 * 0x8A are set, it zeroes the body's three sub-object shorts, moves the
 * body's team node (+0x88) onto team list 8, and sets the sub-state to 2.
 * Finally clears D_8007B0B8 (the pending actor-slot pointer used by
 * draw_actor_model_type35) and restores the previous current actor.
 */
void activate_body_object(void *bodyObject) {
    void *motionState;
    set_current_actor(bodyObject);
    gObjectTypeTable.currentBodyObject = bodyObject;
    gCurrentBodyObject = bodyObject;
    motionState = *(void **)(gActor + 0x10C);
    gCurrentBodyActor = (ActivateBodyActor *)gActor;
    gObjectTypeTable.currentMotionState = motionState;
    ((ActivateBodyActor *)gActor)->subState = 0;
    if (flag_is_set(0x6E, motionState) != 0 && flag_is_set(0x8A) != 0) {
        gCurrentBodyObject->subObj->fieldC = 0;
        gCurrentBodyObject->subObj->fieldE = 0;
        gCurrentBodyObject->subObj->field10 = 0;
        move_node_to_team_list(gCurrentBodyObject->teamNode, 8);
        gCurrentBodyActor->subState = 2;
    }
    D_8007B0B8 = 0;
    restore_current_actor();
}
