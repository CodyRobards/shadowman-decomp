typedef struct { f32 x, y, z; } Vec3_BD98;
typedef struct { u8 pad0[0x18]; u16 flags; } ModelInfo_BD98;
typedef struct { u8 pad0[0xC]; ModelInfo_BD98 *info; } Model_BD98;
typedef struct {
    u8 pad00[0xC];
    Vec3_BD98 motion;
    u8 pad18[4];
    f32 yaw;
    u8 pad20[4];
    Vec3_BD98 position;
    u8 pad30[0x58];
    Model_BD98 *model;
} Actor_BD98;
typedef struct { Actor_BD98 *actor; s32 active; s32 extra; } ActorSlot_BD98;
typedef struct { s32 enabled; u8 pad4[0x12]; s16 count; u8 pad18[8]; ActorSlot_BD98 slots[5]; } SlotList_BD98;
typedef struct { u8 pad0[0x370]; SlotList_BD98 list; } World_BD98;
typedef struct { u8 pad0[8]; s32 unk8; u8 padC[0xC]; s32 unk18; } Mode_BD98;
typedef struct { u8 pad0[0x78]; s32 hit; u8 pad7C[0x1C]; Model_BD98 *model; } Trace_BD98;
typedef struct { u8 pad0[0x22]; s16 unk22; } Anim_BD98;
typedef struct { f32 x, y; } Pair_BD98;

extern World_BD98 gContacts;
extern s32 gApproachPlaced;
extern Mode_BD98 gActorSlots;
extern Trace_BD98 gSweepState;
extern Anim_BD98 gCameraMotion;
extern Actor_BD98 gCamera;
extern f32 gApproachDist;
extern Vec3_BD98 gCameraOffset;
extern s32 gApproachSide;
extern Actor_BD98 *gApproachActor;
void start_motion(void *, void *, s32, s32, s32, s32);
void trace_collision(Vec3_BD98 *, Vec3_BD98 *, f32);
void place_player_at_actor(void);
double sqrt(double);
#define SQ(x) ((x) * (x))

/**
 * Brings the player up to a touchable actor: it freezes the player's motion, starts the approach
 * motion, aims the player's heading along the actor's, then teleports the player to gApproachDist from
 * the actor and rejects the placement when the jump is too large, when the path crosses world
 * geometry, or when a probe above the new position misses the actor's model. A rejected placement
 * restores the saved position and motion and starts motion 0x12; a kept one leaves gApproachActor
 * pointing at the actor.
 */
void try_player_approach(void)
{
    Vec3_BD98 oldPos;
    Vec3_BD98 testPos;
    Vec3_BD98 oldMotion;
    Actor_BD98 *player;
    Actor_BD98 *actor;
    SlotList_BD98 *list;
    s32 i;
    f32 dist;
    f32 movedSq;
    f32 angle;
    f32 yaw;

    if (!gContacts.list.enabled || !gContacts.list.count || gApproachPlaced) {
        return;
    }
    player = &gCamera;
    list = &gContacts.list;
    for (i = 0; i < 5; i++) {
        if (!list->slots[i].active) {
            return;
        }
        if (list->slots[i].actor == NULL) {
            continue;
        }
        actor = list->slots[i].actor;
        if (actor->model->info->flags & 2) {
            oldMotion = player->motion;
            player->motion.x = 0;
            player->motion.y = 0;
            player->motion.z = 0;
            if (gActorSlots.unk8 == 0) {
                if (gActorSlots.unk18 == 0) {
                    start_motion(player, &gCameraMotion, 0x53, 0xA, 0x19, 2);
                } else {
                    start_motion(player, &gCameraMotion, 0x55, 0xA, 0x19, 2);
                }
            } else if (gActorSlots.unk18 == 0) {
                start_motion(player, &gCameraMotion, 0x54, 0xA, 0x19, 2);
            }
            dist = sqrt(SQ(player->position.x - actor->position.x) + SQ(player->position.y - actor->position.y) + SQ(player->position.z - actor->position.z));
            yaw = actor->yaw;
            angle = player->yaw - yaw;
            while (angle < 0.0f) {
                angle += 360.0f;
            }
            while (angle >= 360.0f) {
                angle -= 360.0f;
            }
            if (angle > 90.0f && angle < 270.0f) {
                gApproachSide = -1;
                player->yaw = actor->yaw + 180.0f;
            } else {
                gApproachSide = 1;
                player->yaw = actor->yaw;
            }
            gApproachDist = dist;
            gApproachActor = actor;
            oldPos = player->position;
            place_player_at_actor();
            gCameraOffset.x = player->position.x - oldPos.x;
            gCameraOffset.y = player->position.y - oldPos.y;
            gCameraOffset.z = player->position.z - oldPos.z;
            movedSq = SQ(gCameraOffset.x) + SQ(gCameraOffset.z);
            if (movedSq > 10000.0f) {
                gApproachDist = -dist;
                gApproachActor = actor;
                place_player_at_actor();
                gCameraOffset.x = player->position.x - oldPos.x;
                gCameraOffset.y = player->position.y - oldPos.y;
                gCameraOffset.z = player->position.z - oldPos.z;
                if (movedSq < SQ(gCameraOffset.x) + SQ(gCameraOffset.z)) {
                    gApproachDist = dist;
                    gApproachActor = actor;
                    place_player_at_actor();
                    gCameraOffset.x = player->position.x - oldPos.x;
                    gCameraOffset.y = player->position.y - oldPos.y;
                    gCameraOffset.z = player->position.z - oldPos.z;
                }
                if (SQ(gCameraOffset.x) + SQ(gCameraOffset.z) > 250000.0f) {
                    gApproachActor = NULL;
                    start_motion(player, &gCameraMotion, 0x12, 0xA, 0x19, 2);
                    gCameraMotion.unk22 = 0x4A;
                    player->position = oldPos;
                    player->motion = oldMotion;
                    return;
                }
            }
            trace_collision(&oldPos, &gCamera.position, 1.0f);
            if (gSweepState.hit) {
                gApproachActor = NULL;
                start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x19, 2);
                gCameraMotion.unk22 = 0x4A;
                gCamera.position = oldPos;
                return;
            }
            testPos = gCamera.position;
{ f32 y = testPos.y + 127.0f; testPos.x += 2.0f; testPos.z += 2.0f; testPos.y = y + 150.0f; }
            trace_collision(&gCamera.position, &testPos, 5.0f);
            if (!gSweepState.hit || gSweepState.model != gApproachActor->model) {
                gApproachActor = NULL;
                start_motion(player, &gCameraMotion, 0x12, 0xA, 0x19, 2);
                gCameraMotion.unk22 = 0x4A;
                gCamera.position = oldPos;
            }
            return;
        }
    }
}
