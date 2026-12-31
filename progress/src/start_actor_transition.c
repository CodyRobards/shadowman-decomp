typedef struct { char pad[0x24]; f32 x; f32 y; f32 z; } P;
typedef struct { char pad[8]; P *p; } A;
typedef struct { s32 a, b, c; } V;
extern P gCamera;
extern char gCameraMotion;
extern f32 gTransitionRadiusSq;
extern P gTransitionCenter;
extern void play_sound(s32, void *, s32);
extern void start_motion(void *, void *, s32, s32, s32, s32);

/**
 * Begins the camera transition for a transition actor: stores the actor
 * body's horizontal squared distance from the camera (minus the ROM
 * constant at 0x203084, clamped below to the constant at 0x203088) in
 * gTransitionRadiusSq, copies the actor body position to
 * gTransitionCenter, plays sound -1 at the camera, and starts camera
 * motion 0x3A. Called by update_transition_actor when the player presses
 * action near the actor.
 */
void start_actor_transition(A *entry) {
    P *actorBody = entry->p;
    f32 dx = actorBody->x - gCamera.x;
    f32 dz = actorBody->z - gCamera.z;
    f32 radiusSq = dx * dx + dz * dz - *(f32 *)0x203084;
    f32 minRadiusSq = *(f32 *)0x203088;
    gTransitionRadiusSq = radiusSq;
    if (radiusSq < minRadiusSq) {
        gTransitionRadiusSq = minRadiusSq;
    }
    *(V *)&gTransitionCenter = *(V *)&actorBody->x;
    play_sound(-1, &gCamera.x, 0);
    start_motion(&gCamera, &gCameraMotion, 0x3A, 10, 0x32, 2);
}
