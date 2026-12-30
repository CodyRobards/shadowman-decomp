typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x40]; u8 weaponIndex; u8 pad41[3]; s32 flags; u8 pad48[0x24]; f32 dist; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 heightOffset; u8 pad34[0x38]; } Weapon;
extern void record_actor_aim_points(Vec, Vec, f32);
extern Weapon gWeaponInfo[];
extern Camera *gBody;
extern Vec gCamera[];
extern Actor *gActor;

/**
 * Record this actor's aim points (called by the actor brain update with
 * the actor state and its dist field). Returns 1 without recording when
 * dist is zero. If dist has changed from the ROM constant at 0x2154E4 it
 * is stored and the recorded-aim flag bit (0x400, set by
 * record_actor_aim_points) is cleared so the points are re-recorded.
 * The camera point is gCamera[3] raised by the ROM constant at
 * 0x2154E8; the body point is the body position raised by the current
 * weapon's heightOffset (gWeaponInfo[gActor->weaponIndex]) plus the ROM
 * constant at 0x2154EC. Returns 0 after recording with the ROM constant
 * at 0x2154F0. The state argument is unused here.
 */
s32 try_record_actor_aim_points(s32 state, f32 dist) {
    Vec bodyPoint;
    Vec cameraPoint;

    if (dist == 0.0f) {
        return 1;
    }
    if (gActor->dist != *(f32 *)0x2154E4) {
        gActor->dist = *(f32 *)0x2154E4;
        gActor->flags &= ~0x400;
    }
    cameraPoint.x = gCamera[3].x;
    cameraPoint.y = gCamera[3].y + *(f32 *)0x2154E8;
    cameraPoint.z = gCamera[3].z;
    bodyPoint.x = gBody->pos.x;
    bodyPoint.y = gBody->pos.y + gWeaponInfo[gActor->weaponIndex].heightOffset + *(f32 *)0x2154EC;
    bodyPoint.z = gBody->pos.z;
    record_actor_aim_points(cameraPoint, bodyPoint, *(f32 *)0x2154F0);
    return 0;
}
