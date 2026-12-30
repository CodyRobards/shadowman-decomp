typedef struct { char pad00[0x24]; f32 x, y, z; } CameraPositionBlock;
typedef struct { f32 x, y, z; } MotionImpulseVec;
extern CameraPositionBlock gCamera;
extern MotionImpulseVec gMotionImpulse;
extern f32 gFrameDelta;
void transform_vec3(f32 *, f32 *, void *);
void transform_vec_by_matrix(f32 *, f32 *, void *);

/**
 * Actor behaviour: if the actor's behaviour state is 2, transform the
 * vector from the actor to the camera into the actor's local space
 * (using the rotation at actor+0x34). When the camera is behind the
 * actor (local z < 0), rotate a small impulse sized by
 * gFrameDelta * gBehindActorImpulseRate (the f32 at 0x203888) and
 * accumulate it into gMotionImpulse, the camera-motion impulse vector.
 */
void add_behind_actor_camera_impulse(void *entry) {
    f32 toCamera[3];
    f32 local[3];
    char *actor = *(char **)((char *)entry + 8);
    s32 *state = *(s32 **)(actor + 0x6C);
    register void *rotation;

    if (*state == 2) {
        toCamera[0] = gCamera.x - *(f32 *)(actor + 0x24);
        toCamera[1] = gCamera.y - *(f32 *)(actor + 0x28);
        toCamera[2] = gCamera.z - *(f32 *)(actor + 0x2C);
        rotation = actor + 0x34;
        transform_vec3(toCamera, local, rotation);
        if (local[2] < 0.0f) {
            toCamera[1] = 0.0f;
            toCamera[2] = gFrameDelta * *(f32 *)0x203888;
            toCamera[0] = 0.0f;
            transform_vec_by_matrix(toCamera, local, rotation);
            gMotionImpulse.x += local[0];
            gMotionImpulse.y += local[1];
            gMotionImpulse.z += local[2];
        }
    }
}
