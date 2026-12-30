typedef struct { f32 x, y, z; } V_71C9C;
typedef struct { u8 p0[0x44]; u32 flags; u8 p48[0x24]; f32 unk6C; } T_71C9C;
typedef struct { u8 p0[0x24]; V_71C9C pos; u8 p30[4]; u8 rot[4]; } O_71C9C;
extern O_71C9C *gBody;
extern V_71C9C gAimOrigin;
extern V_71C9C gAttackAimTarget;
extern T_71C9C *gActor;
void transformVector(f32, f32, f32, void *, void *);
void record_actor_aim_points(V_71C9C, V_71C9C, f32);
void set_actor_state(u8);
f32 record_actor_aim_from_body_offset(f32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    f32 ret = gActor->unk6C;
    if (ret == *(f32 *)0x213FCC) {
        gAimOrigin.x = gBody->pos.x;
        gAimOrigin.y = gBody->pos.y + arg1;
        gAimOrigin.z = gBody->pos.z;
        transformVector(arg0, 0.0f, arg2, &gAttackAimTarget, gBody->rot);
        gAttackAimTarget.x = gAimOrigin.x + gAttackAimTarget.x;
        gAttackAimTarget.y = gAimOrigin.y + gAttackAimTarget.y;
        gAttackAimTarget.z = gAimOrigin.z + gAttackAimTarget.z;
        ret = gActor->unk6C;
        record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x213FD0);
    } else {
        gActor->unk6C = *(f32 *)0x213FCC;
        gActor->flags &= ~0x400;
        set_actor_state(arg3);
    }
    return ret;
}
