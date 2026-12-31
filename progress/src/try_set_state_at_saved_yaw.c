typedef struct { char pad[0x1C]; float yaw; } ActorBodyYaw;
typedef struct { char pad[0x2C]; unsigned short savedYaw; } ActorSavedYaw;
extern ActorSavedYaw *gActor;
extern ActorBodyYaw *gBody;
extern void set_actor_state(unsigned char);
extern void turn_body_yaw(float);
extern float absolute_yaw_difference(float, float);

/**
 * Tries to enter the given actor state once the body faces the actor's
 * saved yaw: if the absolute difference between the body yaw (gBody+0x1C)
 * and the saved yaw (gActor+0x2C, read as a float) is below the ROM
 * threshold at 0x2147E4, the state is set and 1 is returned; otherwise the
 * body is turned by the ROM step at 0x2147E8 and 0 is returned. The
 * absolute ROM constant addresses are kept as matching requires.
 */
int try_set_state_at_saved_yaw(unsigned char state) {
    float savedYaw = (float)gActor->savedYaw;
    if (absolute_yaw_difference(gBody->yaw, savedYaw) < *(float *)0x2147E4) {
        set_actor_state(state);
        return 1;
    }
    turn_body_yaw(*(float *)0x2147E8);
    return 0;
}
