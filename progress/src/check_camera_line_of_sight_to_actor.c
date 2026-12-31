typedef struct {
    u8 pad00[0x30];
    f32 heightOffset;
    u8 pad34[0x6C - 0x34];
} LosWeaponInfo;

extern f32 gCamera[];
extern ShadowmanActorBody *gBody;
extern ShadowmanActorNode *gActor;
extern LosWeaponInfo gWeaponInfo[];
#define TRACE_Y_OFFSET (*(f32 *)0x214758)
extern u8 gTraceResultByte;
void trace_line_of_sight(f32 *, f32 *, f32, s32);

/**
 * Check whether the camera has line of sight to the current actor.
 * Traces a sphere sweep (radius 40, mode 3: level BSP with flagged-object
 * fallback) from the actor's body position, raised by the current weapon's
 * height offset, to the camera position (gCamera floats 9..11); both ends
 * get the same ROM float constant added to Y. Returns the trace result
 * byte left by trace_line_of_sight.
 */
u8 check_camera_line_of_sight_to_actor(void) {
    f32 cameraPos[3];
    f32 actorPos[3];

    cameraPos[0] = gCamera[9];
    cameraPos[1] = gCamera[10] + TRACE_Y_OFFSET;
    cameraPos[2] = gCamera[11];
    actorPos[0] = gBody->position[0];
    actorPos[1] = gBody->position[1] + gWeaponInfo[gActor->weaponIndex].heightOffset + TRACE_Y_OFFSET;
    actorPos[2] = gBody->position[2];
    trace_line_of_sight(actorPos, cameraPos, 40.0f, 3);
    return gTraceResultByte;
}
