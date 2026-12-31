typedef struct { f32 x, y, z; } Vec3_80290098;
typedef struct {
    u8 pad00[0xC];
    Vec3_80290098 velocity;
    u8 pad18[0x1C];
    f32 matrix[9];
} Body_80290098;
typedef struct {
    u8 pad00[0x39];
    u8 blocked;
    u8 pad3A[0x60];
    u16 field9A;
} Actor_80290098;
extern Body_80290098 *gBody;
extern Actor_80290098 *gActor;
u32 random_next(void);
void transform_vector(f32, f32, f32, Vec3_80290098 *, f32 *);
void update_object_rotation_matrix(void *);
void turn_body_yaw(f32);
void retire_current_actor(void);
void move_actor(f32, f32, f32, s32);

/**
 * One wander step: builds the body's rotation matrix, transforms (0, 0, forwardDistance)
 * by it and moves the actor by that displacement (with its vertical velocity applied
 * directly, flags 0x60). If move_actor reports the actor blocked (+0x39 set there on a wall
 * hit or fall), the body's velocity is zeroed and the actor either retires (field9A == 1)
 * or turns by a random 63..125 degrees. Called from update_wander_ai mode 2 with 17 or 25.
 */
void step_wandering_actor_forward(f32 forwardDistance) {
    Vec3_80290098 forwardStep;
    f32 zero = 0.0f;

    update_object_rotation_matrix(gBody);
    transform_vector(zero, zero, forwardDistance, &forwardStep, gBody->matrix);
    move_actor(forwardStep.x, gBody->velocity.y, forwardStep.z, 0x60);
    if (gActor->blocked != 0) {
        gBody->velocity.x = zero;
        gBody->velocity.y = zero;
        gBody->velocity.z = zero;
        if (gActor->field9A == 1) {
            retire_current_actor();
        } else {
            turn_body_yaw((f32)((s8)((s32)random_next() % 63) + 0x3F));
        }
    }
}
