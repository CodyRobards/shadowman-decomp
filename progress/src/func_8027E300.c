typedef struct { char pad[0x1C]; float f1C; } T;
typedef struct { char pad[0x2C]; unsigned short f2C; } S;
extern S *gActor;
extern T *gBody;
extern void set_actor_state(unsigned char);
extern void turn_body_yaw(float);
extern float absolute_yaw_difference(float, float);
int func_8027E300(unsigned char arg0) {
    float b = (float)gActor->f2C;
    if (absolute_yaw_difference(gBody->f1C, b) < *(float *)0x2147E4) {
        set_actor_state(arg0);
        return 1;
    }
    turn_body_yaw(*(float *)0x2147E8);
    return 0;
}

