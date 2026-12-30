typedef struct { u8 pad0[0xD]; u8 yawTolerance; u8 yawToleranceAlt; u8 pad1[0x44 - 0xF]; u8 attackDelay; u8 pad2[0x6C - 0x45]; } CommitWeaponInfo;
typedef struct { f32 x, y, z; } CommitVec;
typedef struct {
    u8 pad0[0x2C];
    s16 targetYaw;
    u8 pad1[0x12];
    u8 weaponIndex;
    u8 pad2[3];
    s32 flags;
    s32 aimFlags;
    u8 pad3[8];
    u8 attackDelay;
    u8 pad4[7];
    s8 turnStep;
    u8 pad5[0x13];
    CommitVec position;
} CommitActor;
typedef struct {
    u8 pad0[0x1C];
    f32 yaw;
    u8 pad1[4];
    CommitVec position;
} CommitBody;
extern CommitWeaponInfo gWeaponInfo[];
extern CommitBody *gBody;
extern CommitActor *gActor;
f32 yaw_between_points(void *, void *);
void set_actor_state(u8);

/**
 * Commits the actor to an attack: aims the actor at its own position
 * (actor+0x70) from the body position, stores that yaw as targetYaw,
 * and sets the per-tick turnStep to the weapon's yaw tolerance byte
 * (the alternate byte when flag 0x40 is set), negated when the yaw
 * error (body yaw minus target yaw) is below the wrap limit at
 * 0x2142CC / 0x2142D0 for the error's sign -- i.e. choosing the turn
 * direction. Finally enters attackState and loads attackDelay from
 * the weapon entry. Consumed by turn_body_toward_actor_yaw.
 */
void commit_actor_attack(s32 attackState) {
    CommitWeaponInfo *weaponTable;
    f32 actorPosition[3];
    f32 targetYawF;
    f32 yawError;
    f32 yawErrorLimit;
    u8 turnStepMagnitude;
    CommitWeaponInfo *weaponInfo;

    actorPosition[0] = gActor->position.x;
    actorPosition[1] = gActor->position.y;
    actorPosition[2] = gActor->position.z;
    targetYawF = yaw_between_points(&gBody->position, actorPosition);
    yawErrorLimit = *(f32 *)0x2142cc;
    yawError = gBody->yaw - targetYawF;
    gActor->targetYaw = (s16)(s32)targetYawF;
    if (yawError > 0.0f) {
        yawErrorLimit = *(f32 *)0x2142d0;
    }
    weaponTable = gWeaponInfo;
    weaponInfo = (CommitWeaponInfo *)((u8)gActor->weaponIndex * 0x6c + (char *)weaponTable);
    turnStepMagnitude = weaponInfo->yawTolerance;
    if (gActor->flags & 0x40) {
        turnStepMagnitude = weaponInfo->yawToleranceAlt;
    }
    *(u8 *)&gActor->turnStep = turnStepMagnitude;
    if (yawError < yawErrorLimit) {
        *(u8 *)&gActor->turnStep = -(s32)turnStepMagnitude;
    }
    set_actor_state((u8)attackState);
    gActor->attackDelay = *(u8 *)((char *)((gActor->weaponIndex * 0x6c + (char *)weaponTable)) + 0x44);
}
