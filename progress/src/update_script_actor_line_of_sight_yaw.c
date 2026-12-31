typedef struct { s32 x; f32 y; s32 z; } Vec3I;
typedef s32 M2C_UNK;
M2C_UNK trace_line_of_sight(Vec3I *, Vec3I *, M2C_UNK, M2C_UNK);
extern u8 gFrameCounters[];
extern void *gBody;
extern s32 gTraceResult;
extern struct { u8 pad[0x24]; Vec3I vec; } gCamera;
extern void *gActor;
/**
 * Traces a line of sight from a height-adjusted camera point to a height-adjusted body point (radius
 * bits 0x41200000, mode 3) for the given script-actor object. While the trace reports a hit it counts
 * the object's +1 cooldown byte down by the frame-counter byte (clamped at zero), otherwise it resets
 * that byte to 2; it then stores the wrapped, negated body-minus-actor yaw difference at the object's
 * +0x1C float.
 */
void update_script_actor_line_of_sight_yaw(u8 *scriptActor) {
    Vec3I cameraPoint; Vec3I bodyPoint; f32 wrapStep; f32 yawDiff; f32 lowerBound; f32 wrappedYaw; u8 cooldown;
    cameraPoint = gCamera.vec;
    cameraPoint.y += *(f32 *)0x101f68;
    *(Vec3I *)&bodyPoint = *(Vec3I *)((u8 *)gBody + 0x24);
    bodyPoint.y += *(f32 *)0x101f6c;
    trace_line_of_sight(&cameraPoint, &bodyPoint, 0x41200000, 3);
    cooldown = 2;
    if (gTraceResult == 1) {
        if (scriptActor[1] != 0) {
            if ((s32)(scriptActor[1] - *(s32 *)(gFrameCounters + 4)) < 0) scriptActor[1] = 0;
            else { cooldown = scriptActor[1] - gFrameCounters[7]; scriptActor[1] = cooldown; }
        }
    } else scriptActor[1] = cooldown;
    lowerBound = *(f32 *)0x101f70;
    yawDiff = (*(f32 *)((u8 *)gBody + 0x1c) - *(f32 *)((u8 *)gActor + 0x84)) + lowerBound;
    *(f32 *)(scriptActor + 0x1c) = yawDiff;
    if (yawDiff < 0.0f) *(f32 *)(scriptActor + 0x1c) = yawDiff + *(f32 *)0x101f74;
    wrappedYaw = *(f32 *)(scriptActor + 0x1c);
    wrapStep = *(f32 *)0x101f78;
    if (wrapStep < wrappedYaw) *(f32 *)(scriptActor + 0x1c) = wrappedYaw - wrapStep;
    if (lowerBound < *(f32 *)(scriptActor + 0x1c)) *(f32 *)(scriptActor + 0x1c) = *(f32 *)(scriptActor + 0x1c) - wrapStep;
    *(f32 *)(scriptActor + 0x1c) = -*(f32 *)(scriptActor + 0x1c);
}

