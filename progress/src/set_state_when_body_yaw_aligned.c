typedef struct { char pad[0x1C]; float f1C; } T;
typedef struct { char pad[0x2C]; unsigned short f2C; } S;
extern S *gActor;
extern T *gBody;
extern void set_actor_state(unsigned char);
extern void turn_body_yaw(float);
extern float absolute_yaw_difference(float, float);
/**
 * Compares the body yaw (gBody+0x1C) with the actor's saved yaw (gActor+0x2C, read as float). If the
 * wrapped absolute difference is below the ROM threshold at 0x21475C, switches the actor to stateToSet
 * via set_actor_state and returns 1; otherwise turns the body by the ROM step at 0x214760 via
 * turn_body_yaw and returns 0.
 */
int set_state_when_body_yaw_aligned(int stateToSet) {
    float targetYaw = (float)gActor->f2C;
    if (absolute_yaw_difference(gBody->f1C, targetYaw) < *(float *)0x21475C) {
        set_actor_state(stateToSet);
        return 1;
    }
    turn_body_yaw(*(float *)0x214760);
    return 0;
}

