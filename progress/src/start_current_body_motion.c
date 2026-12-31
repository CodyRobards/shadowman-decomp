typedef struct { s32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[0x18];
    Vec3 rotation;
    Vec3 position;
    u8 pad30[0x7A - 0x30];
    s16 mode;
} ChildActor;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
    s16 fE;
    s16 f10;
} BodySubObj;
typedef struct {
    Vec3 homePosition;
    u8 padC[0xC];
    Vec3 rotation;
    Vec3 position;
    u8 pad30[0x64 - 0x30];
    BodySubObj *subObj;
    u8 pad68[0x71 - 0x68];
    s8 teamId;
    u8 pad72[0x88 - 0x72];
    void *teamNode;
} BodyObject;
typedef struct {
    s16 slot0Motion;
    s16 slot1Motion;
    s16 slot2Motion;
    u8 pad6[0x1C - 0x6];
    u16 flags;
    u8 pad1E[0x34 - 0x1E];
    s32 *motionData;
} MotionState;
typedef struct {
    u8 pad0[0x90];
    s16 status90;
    u8 pad92[0x9A - 0x92];
    s16 subState9A;
    u8 pad9C[0xA6 - 0x9C];
    s16 stateA6;
    u8 padA8[0x10C - 0xA8];
    MotionState *motionState;
} ActorObject;
typedef struct {
    u8 pad0[0x8];
    ChildActor *child;
} MotionEntry;

s32 flag_is_set(s32);
void update_object_rotation_matrix(void *);
void start_motion(void *, void *, s32, s32, s32, s32);
void move_node_to_team_list(void *, s32);
void update_actor_airborne_flag(void);

extern Vec3 D_2142E8;
extern Vec3 D_2142F4;
extern s32 D_8002D4B4;
extern s32 D_800312D0;
extern void *gBody;
extern void *gActor;
extern ActorObject *gCurrentBodyActor;
extern BodyObject *gCurrentBodyObject;

/* Starts motion on the current body when the child actor's mode (+0x7A)
 * reaches 3 (and flag 0x8A is clear). The actor's motion state has all
 * three slots cleared (-1), its flags bit 1 cleared, and start_motion is
 * called on the current body (mode 0: transform copied from the child,
 * f9A = 1, then update_actor_airborne_flag; mode 1: fixed spawn transform from
 * 0x2142E8/0x2142F4, f9A = 2, body node moved to team list 8 if needed).
 * The body's sub-object fields are zeroed, its matrix rebuilt, gBody and
 * gActor are set to the current pair, actor stateA6 becomes 0x8C, and the
 * child mode is cleared. */
void start_current_body_motion(MotionEntry *entry) {
    ChildActor *childActor;
    ActorObject *actor0;
    ActorObject *actor1;
    BodyObject *body;
    s32 spawnMode;
    Vec3 spawnPos;
    Vec3 spawnRot;

    if (flag_is_set(0x8A) != 0) {
        return;
    }
    childActor = entry->child;
    if (childActor->mode != 3) {
        return;
    }
    spawnMode = D_8002D4B4;
    switch (spawnMode) {
    case 0:
        actor0 = gCurrentBodyActor;
        actor0->motionState->motionData = &D_800312D0;
        actor0->motionState->slot2Motion = -1;
        actor0->motionState->slot1Motion = -1;
        actor0->motionState->slot0Motion = -1;
        start_motion(gCurrentBodyObject, actor0->motionState, 0, 10, 10, 2);
        gCurrentBodyActor->status90 = 0;
        gCurrentBodyActor->motionState->flags &= 0xFFFD;
        childActor = entry->child;
        gCurrentBodyObject->position = childActor->position;
        gCurrentBodyObject->homePosition = childActor->position;
        gCurrentBodyObject->rotation = childActor->rotation;
        update_object_rotation_matrix(gCurrentBodyObject);
        gBody = gCurrentBodyObject;
        gActor = gCurrentBodyActor;
        update_actor_airborne_flag();
        body = gCurrentBodyObject;
        body->subObj->fC = 0;
        body->subObj->fE = 0;
        body->subObj->f10 = 0;
        update_object_rotation_matrix(body);
        gCurrentBodyActor->stateA6 = 0x8C;
        gCurrentBodyActor->subState9A = 1;
        break;
    case 1:
        actor1 = gCurrentBodyActor;
        actor1->motionState->motionData = &D_800312D0;
        actor1->motionState->slot2Motion = -1;
        actor1->motionState->slot1Motion = -1;
        actor1->motionState->slot0Motion = -1;
        start_motion(gCurrentBodyObject, actor1->motionState, 1, 10, 10, 2);
        gCurrentBodyActor->status90 = spawnMode;
        gCurrentBodyActor->motionState->flags &= 0xFFFD;
        spawnPos = D_2142E8;
        spawnRot = D_2142F4;
        gCurrentBodyObject->position = spawnPos;
        gCurrentBodyObject->homePosition = spawnPos;
        gCurrentBodyObject->rotation = spawnRot;
        update_object_rotation_matrix(gCurrentBodyObject);
        body = gCurrentBodyObject;
        body->subObj->fC = 0;
        gBody = body;
        body->subObj->fE = 0;
        gActor = gCurrentBodyActor;
        body->subObj->f10 = 0;
        update_object_rotation_matrix(body);
        gCurrentBodyActor->stateA6 = 0x8C;
        gCurrentBodyActor->subState9A = 2;
        if (gCurrentBodyObject->teamId != 8) {
            move_node_to_team_list(gCurrentBodyObject->teamNode, 8);
        }
        break;
    }
    childActor->mode = 0;
}
