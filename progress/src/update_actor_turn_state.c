extern f32 gFrameDelta;
#define K_202DDC (*(f32 *)0x202DDC)
#define K_202DE0 (*(f32 *)0x202DE0)
#define K_202DE4 (*(f32 *)0x202DE4)
#define K_202DE8 (*(f32 *)0x202DE8)
extern ActorTurnVec3 gCameraPos;

f32 distance_between_points(ActorTurnVec3 *, ActorTurnVec3 *);
f32 yaw_between_points(ActorTurnVec3 *, ActorTurnVec3 *);
s32 play_sound(s16, void *, s32);
s32 send_nearby_actors_to_node(void *, f32);
f32 fabsf(f32);

#define K_202DB4 (*(f32 *)0x202DB4)
#define K_202DB8 (*(f32 *)0x202DB8)
#define K_202DBC (*(f32 *)0x202DBC)
#define K_202DC0 (*(f32 *)0x202DC0)
#define K_202DC4 (*(f32 *)0x202DC4)
#define K_202DC8 (*(f32 *)0x202DC8)
#define K_202DCC (*(f32 *)0x202DCC)
#define K_202DD0 (*(f32 *)0x202DD0)
#define K_202DD4 (*(f32 *)0x202DD4)
#define K_202DD8 (*(f32 *)0x202DD8)
#define K_202DEC (*(f32 *)0x202DEC)
#define K_202DF0 (*(f32 *)0x202DF0)

/* Per-frame actor yaw-turn state machine (phases 0-4), called through the
 * actor update table. Phase 0 captures the actor's yaw when the camera is
 * close and roughly ahead of it, then starts a turn (with a sound); phases
 * 1 and 3 step the yaw toward the saved yaw, phase 2 plays the departure
 * sound (or picks phase 4, which snaps the yaw to savedYaw +/- an offset).
 * While a turn is in progress it also forwards nearby actors to this node
 * (40000-unit range) by returning send_nearby_actors_to_node's result. */
s32 update_actor_turn_state(ActorTurnEntry *entry)
{
    ActorTurnNode *actor;
    ActorTurnState *turnState;
    ActorTurnSoundInfo *soundInfo;
    ActorTurnVec3 *actorPos;
    f32 distToCamera;
    f32 yawDelta1;
    f32 yawDelta2;
    f32 yawDelta3;
    f32 headingDiff;
    s32 entryId;
    s32 phase;
    static void *const jtbl_local[5] = {
        &&case0, &&case1, (void *)0x00249C94, &&case3, &&case4
    };

    actor = entry->actor;
    turnState = actor->turnState;
    distToCamera = distance_between_points(&gCameraPos, &actor->position);
    soundInfo = entry->soundInfo;
    phase = turnState->state;
    if (phase >= 5U) {
        goto sw_end;
    }
    goto *jtbl_local[phase];

case0:
    entryId = entry->actorId;
    if (entryId == 0x1A6) {
        goto done;
    }
    turnState->savedYaw = actor->yaw;
    if (!(distToCamera < K_202DB4)) {
        goto sw_end;
    }
    actorPos = &actor->position;
    headingDiff = yaw_between_points(&gCameraPos, actorPos) - turnState->savedYaw;
    if (headingDiff < 0.0f) {
        headingDiff += K_202DB8;
    }
    if (K_202DBC < headingDiff) {
        headingDiff -= K_202DBC;
    }
    headingDiff -= K_202DC0;
    if (!(fabsf(headingDiff) < K_202DC4)) {
        goto sw_end;
    }
    turnState->state = 2;
    do { play_sound(
        ((soundInfo->soundType == 3) ? 0x14C : ((entry->actorId == 0x1A6) ? 0x164 : 0x155)),
        actorPos,
        0); } while (0);
    turnState->turnDirection = 0;
    if (headingDiff < 0.0f) {
        turnState->turnDirection = 1;
    }
    goto sw_end;

case1:
    if (turnState->turnDirection != 0) {
        yawDelta1 = actor->yaw - turnState->savedYaw;
        if (yawDelta1 < K_202DC8) {
            if (entry->actorId == 0x1A6 && K_202DCC < yawDelta1 && turnState->state == 2) {
                do { do { play_sound(0x164, &actor->position, 0); } while (0); } while (0);
                turnState->state = 1;
            }
            actor->yaw = actor->yaw + gFrameDelta * K_202DD0;
            goto sw_end;
        }
    } else {
        yawDelta2 = actor->yaw - turnState->savedYaw;
        if (K_202DD4 < yawDelta2) {
            actor->yaw = actor->yaw - gFrameDelta * K_202DD8;
            goto sw_end;
        }
    }

case2:
    if (turnState->snapMode == 0) {
        if (!(K_202DDC < distToCamera)) {
            goto sw_end;
        }
        turnState->state = 3;
        if (!(soundInfo->soundType == 3)) {
            play_sound(0x154, &actor->position, 0);
        } else {
            play_sound(0x14C, &actor->position, 0);
        }
    }
    else {
        turnState->state = 4;
    }
    goto sw_end;

case3:
    yawDelta3 = actor->yaw - turnState->savedYaw;
    if (fabsf(yawDelta3) < K_202DE0) {
        turnState->state = 0;
        goto sw_end;
    }
    if (0.0f < yawDelta3) {
        actor->yaw = actor->yaw - gFrameDelta * K_202DE4;
    } else {
        actor->yaw = actor->yaw + gFrameDelta * K_202DE8;
    }
    goto sw_end;

case4:
    if (turnState->turnDirection != 0) {
        actor->yaw = turnState->savedYaw + K_202DEC;
    } else {
        actor->yaw = turnState->savedYaw - K_202DF0;
    }
    goto sw_end;

sw_end:
    if (turnState->state != 0) {
        return send_nearby_actors_to_node(actor, 40000.0f);
    }
done:
    ;
}
