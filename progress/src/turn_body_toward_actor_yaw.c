typedef struct { u8 pad0[0xD]; s8 yawTolerance; s8 yawToleranceAlt; u8 pad1[0x6C - 0xF]; } WeaponTurnInfo;
typedef struct { u8 pad0[0x2C]; u16 targetYaw; u8 pad1[0x12]; u8 weaponIndex; u8 pad2[3]; s32 flags; u8 pad3[0x14]; s8 turnStep; } ActorYawTurnNode;
typedef struct { u8 pad0[0x1C]; f32 yaw; } ActorBodyYaw;
extern WeaponTurnInfo gWeaponInfo[];
extern ActorBodyYaw *gBody;
extern ActorYawTurnNode *gActor;
void set_actor_state(s32);
void turn_body_yaw(f32);
f32 absolute_yaw_difference(f32, f32);

/**
 * Turns the current actor body toward the actor's target yaw.
 * The allowed error is the weapon entry's yawTolerance (yawToleranceAlt
 * when actor flag 0x40 is set). Within tolerance -- or when turnStep is
 * 0, meaning snap instantly -- the body yaw snaps to the target, the
 * actor state becomes nextState, flags 0x40 and 0x400000 are cleared,
 * and 1 is returned. Otherwise the body turns by turnStep degrees for
 * this tick and 0 is returned.
 */
s32 turn_body_toward_actor_yaw(u8 nextState) {
    WeaponTurnInfo *weaponTable = gWeaponInfo;
    WeaponTurnInfo *weaponInfo = &weaponTable[gActor->weaponIndex];
    s8 yawTolerance = weaponInfo->yawTolerance;
    u16 targetYaw = gActor->targetYaw;
    f32 currentYaw = gBody->yaw;

    if (gActor->flags & 0x40) {
        yawTolerance = weaponInfo->yawToleranceAlt;
    }
    if (absolute_yaw_difference(currentYaw, targetYaw) <= yawTolerance || gActor->turnStep == 0) {
        gBody->yaw = gActor->targetYaw;
        set_actor_state(nextState);
        gActor->flags &= ~0x40;
        gActor->flags &= ~0x400000;
        return 1;
    }
    turn_body_yaw(gActor->turnStep);
    return 0;
}
