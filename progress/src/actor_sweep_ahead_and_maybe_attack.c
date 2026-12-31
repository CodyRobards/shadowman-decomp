typedef struct { f32 x, y, z; } Vec3_8028633C;
typedef struct { u8 pad[0x24]; f32 x, y, z; } Obj_8028633C;
void transform_vector(f32, f32, f32, void *, void *);
void run_trace_sweep_with_mode(void *, void *, f32, s32);
void draw_sweep_debug_segment(Vec3_8028633C, Vec3_8028633C, s32, s32, s32);
void actor_enter_state_3(void);
void commit_actor_attack(s32);
extern u8 *gBody;
extern s32 gTraceResult;
extern Obj_8028633C gCamera;
extern u8 *gActor;

/**
 * Sweeps a radius-10 segment from the actor body (raised by the constant at 0x214F5C) to 175 units
 * ahead of it, tracing with mode 7 and passing the endpoints to the empty debug-draw stub
 * draw_sweep_debug_segment. On a hit (gTraceResult == 1) it marks the actor's +0x94 field, then either commits
 * attack state 6 on the camera position when the yaw difference is exactly 0, or enters actor state 3;
 * returns 1 on a hit, 0 otherwise.
 */
s32 actor_sweep_ahead_and_maybe_attack(f32 yawDifference) {
    Vec3_8028633C sweepStart;
    Vec3_8028633C sweepEnd;
    s32 traceResult;

    transform_vector(0.0f, 0.0f, 0.0f, &sweepStart, gBody + 0x34);
    sweepStart.x += *(f32 *)(gBody + 0x24);
    sweepStart.z += *(f32 *)(gBody + 0x2C);
    sweepStart.y += *(f32 *)(gBody + 0x28) + *(f32 *)0x214F5C;
    transform_vector(0.0f, 0.0f, 175.0f, &sweepEnd, gBody + 0x34);
    sweepEnd.x += sweepStart.x;
    sweepEnd.y += sweepStart.y;
    sweepEnd.z += sweepStart.z;
    run_trace_sweep_with_mode(&sweepStart, &sweepEnd, 10.0f, 7);
    draw_sweep_debug_segment(sweepStart, sweepEnd, 0xFF, 0, 0xFF);
    traceResult = gTraceResult;
    if (traceResult == 1) {
        *(s16 *)(gActor + 0x94) = traceResult;
        if (yawDifference == 0.0f) {
            *(s32 *)(gActor + 0x44) |= 0x40;
            *(f32 *)(gActor + 0x70) = gCamera.x;
            *(f32 *)(gActor + 0x74) = gCamera.y;
            *(f32 *)(gActor + 0x78) = gCamera.z;
            commit_actor_attack(6);
            return 1;
        }
        actor_enter_state_3();
        return 1;
    }
    return 0;
}
