typedef struct {
    u8 pad00[0x18];
    f32 pitch;
    f32 yaw;
    f32 roll;
    f32 posX, posY, posZ;
    u8 pad30[4];
    u8 matrix34[4];
} AimBody;

typedef struct {
    u8 pad00[4];
    f32 x, y, z;
    u8 pad10[0x34 - 0x10];
} PathNode;

typedef struct {
    u8 pad00[0x1A];
    s16 pathNodeIndex;
    u8 pad1C[0x2C - 0x1C];
    u16 savedYaw;
    u8 pad2E[0x3B - 0x2E];
    u8 state;
    u8 pad3C[0x40 - 0x3C];
    u8 kind;
    u8 pad41[3];
    u32 flags;
    u8 pad48[0x5A - 0x48];
    s16 flag5A;
    u8 pad5C[0x70 - 0x5C];
    f32 aimX, aimY, aimZ;
    u8 pad7C[0x90 - 0x7C];
    u16 loopSoundStarted;
    u8 pad92[2];
    u16 aimMode;
    u16 effectTimer;
    u16 effectFinished;
    u16 nodeApproachInit;
    u8 pad9C[4];
    s16 yawClampLimit;
    u8 padA2[2];
    s16 effectRestartFlag;
    s16 aimDelayTimer;
    u8 padA8[2];
    s16 pitchTimer;
    s16 yawTurnStep;
    s16 yawTurnRate;
    f32 savedPosX, savedPosY, savedPosZ;
    f32 pitchStep;
    u8 padC0[4];
    f32 fieldC4;
    f32 velX, velY, velZ;
    u8 padD4[0x108 - 0xD4];
    s32 soundHandle;
} AimActor;

extern AimActor *gActor;
extern AimBody *gBody;
extern PathNode *gNodes;
extern S_D_80075568_Layout gCamera;
extern s32 gFixedSpotLightActive;
extern f32 gSavedCameraRangeCheck;
extern f32 gSavedTargetNodeRange;
extern f32 gYawMatrix;
extern f32 D_80031C6C;

s32 random_next(void);
void push_view_matrix(f32 *);
void pop_view_matrix(f32 *);
void build_yaw_matrix(f32);
void build_z_rotation_matrix(f32);
void transform_vector(f32, f32, f32, f32 *, void *);
void set_actor_state(u8);
void turn_body_yaw(f32);
f32 absolute_yaw_difference(f32, f32);
f32 get_actor_range_or_sentinel(f32);
f32 get_actor_yaw_difference(void);
void handle_anim_state_2_and_start_sound(void);
void trigger_actor_reaction_once(void);
void play_sound(s32, void *, s32);
void stop_sound(s32, void *);
u8 refresh_actor_line_of_sight_if_due(void);
f32 distance_within_radius(f32, f32, f32, f32, f32, f32, f32);
void apply_actor_damage(void);
void select_farthest_actor_node(void);
void update_actor_aim_timer(s32, void *);
void integrate_body_velocity(f32, f32, f32, f32);
void spawn_actor_effect_toward_camera(f32, f32, f32);
extern f32 fabsf(f32);
extern f64 fabs(f64);

typedef struct { f32 x, y, z; } Vec3;

/**
 * Updates an aiming actor: applies damage, runs its timers and the line-of-sight gate, positions the
 * fixed spotlight for kind 0x33, turns the body toward the current aim target (path node or camera)
 * with a clamped yaw step, then by state moves toward its path node (0), runs the aim timer (2), picks
 * a new aim target (0x14), or falls back to aiming (0xE).
 */
void update_actor_aim_behaviour(void) {
    Vec3 spotlightPos;
    f32 nodePos[3];
    f32 savedAimPos[3];
    AimActor *actor;
    AimBody *body;
    PathNode *targetNode;
    PathNode *nodeTable;
    f32 yawValue;
    f32 rangeSentinel;
    f32 absYawStep;
    f32 dx, dy, dz;
    f32 targetRange;
    u8 unusedArg;

    if (gActor->flags & 0x10000000) {
        return;
    }
    apply_actor_damage();
    gFixedSpotLightActive = 0;
    if (gActor->aimDelayTimer != 0) {
        gActor->aimDelayTimer--;
    }
    if (--gActor->pitchTimer <= 0) {
        gActor->pitchTimer = random_next() % 15 + 15;
        if (gBody->pitch > *(f32 *)0x2143F0) {
            gActor->pitchStep = *(f32 *)0x2143F4;
        }
        if (gBody->pitch < *(f32 *)0x2143F8) {
            gActor->pitchStep = *(f32 *)0x2143FC;
        }
    }
    if (!refresh_actor_line_of_sight_if_due()) {
        return;
    }
    if (gActor->loopSoundStarted == 0) {
        gActor->loopSoundStarted = 1;
        play_sound(-1, &gBody->posX, 0);
    }
    if (gActor->kind == 0x33) {
        gFixedSpotLightActive = 1;
        transform_vector(0.0f, 0.0f, 187.0f, &spotlightPos.x, gBody->matrix34);
        spotlightPos.x += gBody->posX;
        spotlightPos.y += gBody->posY - *(f32 *)0x214400;
        spotlightPos.z += gBody->posZ;
        build_yaw_matrix(gBody->yaw + *(f32 *)0x214404);
        build_z_rotation_matrix(gBody->roll + *(f32 *)0x214408);
        push_view_matrix(&gYawMatrix);
        pop_view_matrix(&D_80031C6C);
        *(Vec3 *)((u8 *)&D_80031C6C - 0x1C) = spotlightPos;
    }
    if (gActor->state != 0) {
        gSavedCameraRangeCheck = get_actor_range_or_sentinel(*(f32 *)0x21440C);
        if (gActor->aimDelayTimer < 0x33) {
            if (gActor->effectRestartFlag != 0) {
                gActor->effectRestartFlag = 0;
                play_sound(-1, &gBody->posX, 0);
                gActor->effectTimer += 0x28;
            }
            if (gActor->effectTimer != 0) {
                gActor->effectTimer--;
                if (gActor->effectTimer == 0 && gActor->effectFinished == 0) {
                    gActor->effectFinished = 1;
                }
                if (!(gActor->effectTimer & 3)) {
                    if (gActor->kind == 8) {
                        spawn_actor_effect_toward_camera(*(f32 *)0x214410, *(f32 *)0x214414, -310.0f);
                    } else {
                        spawn_actor_effect_toward_camera(*(f32 *)0x214418, *(f32 *)0x21441C, -187.0f);
                    }
                }
            }
        }
        gBody->pitch += gActor->pitchStep;
        if (gActor->yawTurnRate > 0) {
            if (gActor->yawTurnStep < gActor->yawClampLimit) {
                gActor->yawTurnStep += gActor->yawTurnRate;
            } else {
                gActor->yawTurnStep = gActor->yawClampLimit;
            }
        } else {
            if (gActor->yawTurnStep > -gActor->yawClampLimit) {
                gActor->yawTurnStep += gActor->yawTurnRate;
            } else {
                gActor->yawTurnStep = -gActor->yawClampLimit;
            }
        }
        if (gActor->aimMode == 1 || gActor->aimMode == 2) {
            yawValue = get_actor_yaw_difference() + *(f32 *)0x214420;
            if (yawValue < 0.0f) {
                yawValue += *(f32 *)0x214424;
            }
            if (*(f32 *)0x214428 < yawValue) {
                yawValue -= *(f32 *)0x214428;
            }
            if (*(f32 *)0x21442C < yawValue && yawValue < *(f32 *)0x214430) {
                gActor->yawTurnStep = gActor->yawTurnStep * *(f32 *)0x214434;
                gActor->yawTurnRate = gActor->yawTurnRate * *(f32 *)0x214434;
            }
            turn_body_yaw(gActor->yawTurnStep);
        } else if (gActor->yawTurnStep != 0) {
            savedAimPos[0] = gActor->aimX;
            savedAimPos[1] = gActor->aimY;
            savedAimPos[2] = gActor->aimZ;
            yawValue = gBody->yaw;
            gActor->velZ = *(f32 *)0x214438;
            absYawStep = fabs(gActor->yawTurnStep);
            if (absYawStep < absolute_yaw_difference(yawValue, gActor->savedYaw)) {
                turn_body_yaw(gActor->yawTurnStep);
                return;
            }
        }
    }
    integrate_body_velocity(gActor->velX, gActor->velY, gActor->velZ, 0.93f);
    actor = gActor;
    switch (actor->state) {
    case 0:
        if (actor->nodeApproachInit == 0) {
            actor->nodeApproachInit = 1;
            nodePos[0] = gNodes[actor->pathNodeIndex].x;
            nodePos[1] = gNodes[actor->pathNodeIndex].y;
            nodePos[2] = gNodes[actor->pathNodeIndex].z;
            actor->velX = (nodePos[0] - gBody->posX) * *(f32 *)0x21443C;
            actor->velY = (nodePos[1] - gBody->posY) * *(f32 *)0x21443C;
            actor->velZ = (nodePos[2] - gBody->posZ) * *(f32 *)0x21443C;
            stop_sound(actor->soundHandle, actor);
            handle_anim_state_2_and_start_sound();
        }
        turn_body_yaw((random_next() & 0xF) + 0xF);
        if (gBody->pitch < *(f32 *)0x214440) {
            gBody->pitch = gBody->pitch + *(f32 *)0x214444;
        }
        body = gBody;
        body->posX += gActor->velX;
        body->posY += gActor->velY;
        body->posZ += gActor->velZ;
        nodeTable = gNodes;
        targetNode = (PathNode *)(gActor->pathNodeIndex * sizeof(PathNode) + (intptr_t)nodeTable);
        dx = targetNode->x - body->posX;
        dy = targetNode->y - body->posY;
        dz = targetNode->z - body->posZ;
        if (fabsf(dx) + fabsf(dz) + fabsf(dy) < *(f32 *)0x214448 || body->posY < targetNode->y) {
            play_sound(0x52, &body->posX, 0);
            trigger_actor_reaction_once();
            set_actor_state(1);
        }
        break;
    case 2:
        update_actor_aim_timer(0x14, actor);
        break;
    case 0x14:
        gActor->yawClampLimit = 6;
        gActor->fieldC4 = *(f32 *)0x21444C;
        select_farthest_actor_node();
        gActor->aimMode = 0;
        gActor->velZ = *(f32 *)0x214450;
        if (gActor->effectTimer != 0) {
            gActor->velZ = 0.0f;
            gActor->velX = 0.0f;
        }
        gActor->aimX = gActor->savedPosX;
        gActor->aimY = gActor->savedPosY;
        gActor->aimZ = gActor->savedPosZ;
        targetRange = distance_within_radius(gActor->savedPosX, gActor->savedPosY, gActor->savedPosZ, gBody->posX, gBody->posY, gBody->posZ, *(f32 *)0x214454);
        rangeSentinel = *(f32 *)0x214458;
        gSavedTargetNodeRange = targetRange;
        if (targetRange != rangeSentinel) {
                gActor->velZ = 0.0f;
            gActor->velX = 0.0f;
            gActor->aimX = gCamera.pos.x;
            gActor->aimY = gCamera.pos.y;
            gActor->aimZ = gCamera.pos.z;
            gActor->aimMode = 2;
            gActor->yawClampLimit = 6;
        }
        if (gActor->aimMode != 0 || gActor->aimDelayTimer != 0) {
            if (gActor->aimDelayTimer != 0 || gSavedCameraRangeCheck != rangeSentinel) {
                gActor->aimMode = 1;
                gActor->velZ = 0.0f;
                gActor->aimX = gCamera.pos.x;
                gActor->aimY = gCamera.pos.y;
                gActor->aimZ = gCamera.pos.z;
                gActor->yawClampLimit = 2;
            }
                if (gActor->aimDelayTimer == 0 && (gSavedTargetNodeRange == *(f32 *)0x21445C || gSavedCameraRangeCheck == *(f32 *)0x21445C)) {
                gActor->aimMode = 0;
                gActor->yawClampLimit = 6;
                gActor->velZ = *(f32 *)0x214460;
                gActor->aimX = gActor->savedPosX;
                gActor->aimY = gActor->savedPosY;
                gActor->aimZ = gActor->savedPosZ;
            }
        }
        set_actor_state(2);
        break;
    case 0xE:
        actor->flag5A = 1;
        actor->flags &= ~0x2000;
        set_actor_state(2);
        break;
    }
}
