typedef struct { f32 x, y, z; } V_71C9C;
typedef struct { u8 p0[0x44]; u32 flags; u8 p48[0x24]; f32 unk6C; } T_71C9C;
typedef struct { u8 p0[0x24]; V_71C9C pos; u8 p30[4]; u8 rot[4]; } O_71C9C;
extern O_71C9C *gBody;
extern V_71C9C D_8007AFC0;
extern V_71C9C D_8007AFD0;
extern T_71C9C *gActor;
void transformVector(f32, f32, f32, void *, void *);
void func_8026FCC4(V_71C9C, V_71C9C, f32);
void set_actor_state(u8);
f32 func_80271C9C(f32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    f32 ret = gActor->unk6C;
    if (ret == *(f32 *)0x213FCC) {
        D_8007AFC0.x = gBody->pos.x;
        D_8007AFC0.y = gBody->pos.y + arg1;
        D_8007AFC0.z = gBody->pos.z;
        transformVector(arg0, 0.0f, arg2, &D_8007AFD0, gBody->rot);
        D_8007AFD0.x = D_8007AFC0.x + D_8007AFD0.x;
        D_8007AFD0.y = D_8007AFC0.y + D_8007AFD0.y;
        D_8007AFD0.z = D_8007AFC0.z + D_8007AFD0.z;
        ret = gActor->unk6C;
        func_8026FCC4(D_8007AFC0, D_8007AFD0, *(f32 *)0x213FD0);
    } else {
        gActor->unk6C = *(f32 *)0x213FCC;
        gActor->flags &= ~0x400;
        set_actor_state(arg3);
    }
    return ret;
}
