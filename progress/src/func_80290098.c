typedef struct { f32 x, y, z; } V3_80290098;
typedef struct {
    u8 pad0[0xC];
    V3_80290098 pos;
    u8 pad18[0x1C];
    f32 mtx[9];
} Obj_80290098;
typedef struct {
    u8 pad0[0x39];
    u8 unk39;
    u8 pad3A[0x60];
    u16 unk9A;
} Unk_80290098;
extern Obj_80290098 *gBody;
extern Unk_80290098 *gActor;
u32 randomNext(void);
void transformVector(f32, f32, f32, V3_80290098 *, f32 *);
void update_object_rotation_matrix(void *);
void turn_body_yaw(f32);
void func_802737DC(void);
void move_actor(f32, f32, f32, s32);

void func_80290098(f32 arg0) {
    V3_80290098 out;
    f32 zero = 0.0f;

    update_object_rotation_matrix(gBody);
    transformVector(zero, zero, arg0, &out, gBody->mtx);
    move_actor(out.x, gBody->pos.y, out.z, 0x60);
    if (gActor->unk39 != 0) {
        gBody->pos.x = zero;
        gBody->pos.y = zero;
        gBody->pos.z = zero;
        if (gActor->unk9A == 1) {
            func_802737DC();
        } else {
            turn_body_yaw((f32)((s8)((s32)randomNext() % 63) + 0x3F));
        }
    }
}

