typedef struct { char pad[0x1C]; float f1C; } T;
typedef struct { char pad[0x2C]; unsigned short f2C; } S;
extern S *gActor;
extern T *gBody;
extern void set_actor_state(unsigned char);
extern void func_80270E0C(float);
extern float func_802712B0(float, float);
int func_8027E300(unsigned char arg0) {
    float b = (float)gActor->f2C;
    if (func_802712B0(gBody->f1C, b) < *(float *)0x2147E4) {
        set_actor_state(arg0);
        return 1;
    }
    func_80270E0C(*(float *)0x2147E8);
    return 0;
}

