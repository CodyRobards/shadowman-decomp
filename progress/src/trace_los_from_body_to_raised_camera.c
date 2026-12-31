extern s32 trace_line_of_sight(f32 *, f32 *, f32, s32);
extern void *gBody;
extern u8 gTraceResultByte;
extern s32 gCamera;

/**
 * Traces line of sight from the current actor body position (gBody +0x24) to the camera position
 * (gCamera +0x24) raised by the ROM constant at 0x215640, using a radius-20 level-BSP sphere sweep,
 * and returns the trace result byte. update_wander_ai treats a zero result (with the target in range)
 * as the cue to respawn the actor at the camera.
 */
u8 trace_los_from_body_to_raised_camera(void) {
    register s32 *cameraBase;
    f32 toCameraPos[3];
    f32 fromBodyPos[3];

    cameraBase = &gCamera;
    toCameraPos[0] = (*(f32 *)((char *)(cameraBase) + 0x24));
    toCameraPos[1] = (*(f32 *)((char *)(cameraBase) + 0x28)) + *(f32 *)0x215640;
    toCameraPos[2] = (*(f32 *)((char *)(cameraBase) + 0x2C));
    fromBodyPos[0] = (*(f32 *)((char *)(gBody) + 0x24));
    fromBodyPos[1] = (*(f32 *)((char *)(gBody) + 0x28));
    fromBodyPos[2] = (*(f32 *)((char *)(gBody) + 0x2C));
    trace_line_of_sight(fromBodyPos, toCameraPos, 20.0f, 1);
    return gTraceResultByte;
}
