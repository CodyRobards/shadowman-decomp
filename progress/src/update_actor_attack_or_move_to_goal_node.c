typedef struct { f32 x, y, z; } Vec;
typedef struct {
    u8 pad00[0xC];
    s32 unkC;
    s32 unk10;
    u8 pad14[2];
    s16 node;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[2];
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x17];
    u8 unk3B;
    u8 unk3C;
    u8 pad3D[3];
    u8 kind;
    u8 pad41[3];
    s32 unk44;
    s32 unk48;
    u8 pad4C[3];
    s8 unk4F;
    u8 pad50[0x1C];
    f32 unk6C;
    Vec dest;
} Brain;
typedef struct { u8 pad[0x24]; Vec pos; } Actor;
typedef struct { s32 kind; Vec pos; u8 pad[0x24]; } Node;
typedef struct { u8 pad[0x30]; f32 height; u8 pad34[0x38]; } KindInfo;
typedef struct { u8 pad[0x18]; s16 unk18; u8 pad1A[0x1A]; } WeaponInfo;

extern Brain *gActor;
extern Actor *gBody;
extern Actor gCamera;
extern Node *gNodes;
extern s32 *gNodeGoalDistances;
extern s32 gNodeSearchGoal;
extern s32 gLevelId;
extern KindInfo gWeaponInfo[];
extern WeaponInfo gLevels[];
extern s16 gCameraGoalNode;
extern f32 gSavedActorTimer;
extern f32 gAimYawNearLimit;
extern f32 gAimYawFarLimit;

s32 random_next(void);
void actor_enter_state_3(void);
void set_actor_state(u8);
s16 find_next_node_toward_goal(s16, s16);
s16 find_best_aligned_junction_node(s16);
s32 get_node_count(void);
void commit_actor_attack(s32);
void advance_actor_node_sequence(u8);
void record_actor_aim_points(Vec, Vec, f32);
u16 get_actor_weapon_stat_decile(void);
f32 get_actor_yaw_difference(void);
f32 get_actor_range_or_sentinel(f32);
s32 try_commit_attack_5_if_off_target(void);

static inline void setDest(s16 node) {
    s32 index = node;
    get_node_count();
    gActor->dest.x = gNodes[index].pos.x;
    gActor->dest.y = gNodes[index].pos.y;
    gActor->dest.z = gNodes[index].pos.z;
}

/**
 * Actor attack/move decision (state 4, usually called with attack state 5): if a goal node is set,
 * step toward it and commit attack 5, giving up to state 3/0x10 on arrival; otherwise record aim
 * points at the camera and, gated by the weapon-stat decile, target range and yaw window, either enter
 * state 3 or commit the caller's attackState.
 */
void update_actor_attack_or_move_to_goal_node(s32 attackState) {
    Vec aimOrigin;
    Vec aimTarget;
    s16 node;
    s16 nextNode;
    s16 junctionNode;
    s32 goalDistance;
    s16 savedMode;
    f32 yawDifference;
    s32 initialMode = gActor->unk3C;

    if (gActor->unk20 != -1) {
        gActor->unk18 = gActor->unk22 = gActor->unk20;
    }
    if (gActor->unk22 == -1) {
        if (gActor->unk4F != 0) {
            gActor->unk22 = gActor->unk18;
        }
    }
    if (gActor->unk22 != -1) {
        if (initialMode != 3) {
            set_actor_state(0xB);
            return;
        }
        if (gActor->unk22 == -2) {
            gActor->unk18 = gCameraGoalNode;
        }
        node = gActor->node;
        if (gActor->unk18 == gCameraGoalNode && gNodeSearchGoal == gActor->unk18) {
            goalDistance = gNodeGoalDistances[node];
            if (goalDistance == -1) {
                if (gActor->kind == 0x24 && random_next() % 100 < 50 && (gActor->unk48 & 0x1000)) {
                    gActor->unk3C = 2;
                    gActor->unk22 = goalDistance;
                    actor_enter_state_3();
                    return;
                }
                gActor->unk44 &= ~0x8000;
                gActor->unk4F = 0;
                gActor->unk3C = 2;
                set_actor_state(0x10);
                return;
            }
        }
        nextNode = find_next_node_toward_goal(gActor->node, gActor->unk18);
        gActor->unk1E = node;
        if (nextNode == -1) return;
        if (nextNode == node && gActor->unkC == 0 && gActor->unk4F == 0) {
            gActor->unk22 = -1;
            actor_enter_state_3();
            return;
        }
        if (gActor->unk4F != 0) {
            if (--gActor->unk4F <= 0) {
                gActor->unk22 = -1;
            }
        }
        node = nextNode;
        gActor->unk1A = node;
        setDest(node);
        gActor->unk3C = 3;
        gActor->unk44 |= 0x40;
        commit_actor_attack(5);
        return;
    }
    gActor->unk22 = -1;
    gActor->unk44 &= ~0x40000000;
    if (gActor->unkC != 0) {
        if (gActor->unk10 == 0) {
            gActor->unk10 = gActor->unkC;
        }
        gActor->unk44 |= 0x40;
        advance_actor_node_sequence(gActor->unk3B);
        return;
    }
    gActor->dest.x = gCamera.pos.x;
    gActor->dest.y = gCamera.pos.y;
    gActor->dest.z = gCamera.pos.z;
    aimTarget.x = gCamera.pos.x;
    aimTarget.y = gCamera.pos.y + -70.0f;
    aimTarget.z = gCamera.pos.z;
    aimOrigin.x = gBody->pos.x;
    aimOrigin.y = gBody->pos.y + gWeaponInfo[gActor->kind].height + 60.000004f;
    if (gActor->kind == 0x1F) {
        aimTarget.y += 100.0f;
    }
    aimOrigin.z = gBody->pos.z;
    gSavedActorTimer = gActor->unk6C;
    if (gSavedActorTimer == -1.0f) {
        record_actor_aim_points(aimOrigin, aimTarget, 1.0f);
        return;
    }
    gActor->unk6C = -1.0f;
    gActor->unk44 &= ~0x400;
    if (gActor->unk48 & 0x1000) {
        gSavedActorTimer = 1.0f;
    }
    if (gSavedActorTimer == 0.0f) {
        gActor->unk44 |= 0x40000000;
    }
    if (get_actor_weapon_stat_decile() == 0) {
        actor_enter_state_3();
        return;
    }
    if (gActor->unk44 & 0x1000000) {
        savedMode = initialMode;
        if (savedMode != 3) {
            set_actor_state(0xB);
            return;
        }
        junctionNode = find_best_aligned_junction_node(gActor->node);
        setDest(junctionNode);
        gActor->unk18 = gActor->unk1A = junctionNode;
        gActor->unk3C = 3;
        gActor->unk44 |= 0x40;
        commit_actor_attack(5);
        return;
    }
    if (gLevels[gLevelId].unk18 == 0) {
        if (gSavedActorTimer > 0.0f) {
            gActor->unk44 &= ~0x40000000;
            actor_enter_state_3();
            return;
        }
        gSavedActorTimer = 0.0f;
    }
    if (gSavedActorTimer > 0.0f) {
        gActor->unk44 &= ~0x40000000;
        if (get_actor_weapon_stat_decile() != 9 && get_actor_weapon_stat_decile() >= 7 && !(gActor->unk48 & 0x800) && gActor->unk4F == 0 &&
            (random_next() & 0x7F) > 60) {
            gActor->unk4F = (random_next() & 3) + 2;
            gActor->unk18 = gActor->unk22 = gCameraGoalNode;
        }
        if (get_actor_weapon_stat_decile() != 9) {
            if (gActor->unkC != 0) {
                gActor->unk10 = gActor->unkC;
                return;
            }
            actor_enter_state_3();
            return;
        }
        gActor->unk18 = gActor->unk22 = gCameraGoalNode;
        return;
    }
    gActor->unk44 &= ~0x40;
    gActor->unk3C = 4;
    if (get_actor_weapon_stat_decile() == 1) {
        yawDifference = get_actor_yaw_difference();
        if (get_actor_range_or_sentinel(1000.0f) == -1.0f || yawDifference < gAimYawNearLimit || yawDifference > gAimYawFarLimit) {
            actor_enter_state_3();
            return;
        }
    }
    if (get_actor_weapon_stat_decile() == 2) {
        yawDifference = get_actor_yaw_difference();
        if (get_actor_range_or_sentinel(1500.0f) == -1.0f || yawDifference < gAimYawNearLimit || yawDifference > gAimYawFarLimit) {
            actor_enter_state_3();
            return;
        }
    }
    if (get_actor_weapon_stat_decile() == 3) {
        if (get_actor_range_or_sentinel(1500.0f) == -1.0f) {
            actor_enter_state_3();
            return;
        }
    }
    if (get_actor_weapon_stat_decile() == 4) {
        if (get_actor_range_or_sentinel(3000.0f) == -1.0f) {
            actor_enter_state_3();
            return;
        }
    }
    gActor->unk4F = 0;
    commit_actor_attack((u8)attackState);
    try_commit_attack_5_if_off_target();
}
