#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
void playSound(s32, void *, s32);
void transformVector(f32, f32, f32, f32 *, void *);
void send_nearby_actors_to_node(void *, f32);
void register_actor_spawn(void *, s32);
extern s32 gFrameTicks;
void func_8025B49C(void *arg0) {
    f32 sp[3];
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, void **, 8);
    temp_s1 = M2C_FIELD(temp_s0, void **, 0x6C);
    if (M2C_FIELD(temp_s1, s32 *, 0) != 1) send_nearby_actors_to_node(temp_s0, 40000.0f);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    switch ((u32)temp_v1) {
    case 0:
        M2C_FIELD(temp_s1, s32 *, 0) = 1;
        if (M2C_FIELD(temp_s0, s16 *, 0x7A) == 0x7F) {
            M2C_FIELD(temp_s0, s16 *, 0x7A) = 1;
            transformVector(0.0f, 0.0f, (f32) M2C_FIELD(temp_s0, s16 *, 0x7C), &sp[0], (u8 *)temp_s0 + 0x34);
            M2C_FIELD(temp_s0, f32 *, 0x24) = M2C_FIELD(temp_s0, f32 *, 0x24) + sp[0];
            M2C_FIELD(temp_s0, f32 *, 0x28) = M2C_FIELD(temp_s0, f32 *, 0x28) + sp[1];
            M2C_FIELD(temp_s0, f32 *, 0x2C) = M2C_FIELD(temp_s0, f32 *, 0x2C) + sp[2];
            M2C_FIELD(temp_s1, s32 *, 0) = 3;
            return;
        }
        return;
    case 1:
        if (M2C_FIELD(temp_s0, s16 *, 0x7A) == 1) {
            M2C_FIELD(temp_s1, s32 *, 0) = 2;
            M2C_FIELD(temp_s1, s32 *, 4) = M2C_FIELD(temp_s0, s16 *, 0x7C);
            playSound(0x170, (u8 *)temp_s0 + 0x24, 0);
            register_actor_spawn(temp_s0, 0x7F);
            return;
        }
        break;
    case 2:
        var_a2 = gFrameTicks * 2;
        temp_v1_2 = M2C_FIELD(temp_s1, s32 *, 4) - var_a2;
        M2C_FIELD(temp_s1, s32 *, 4) = temp_v1_2;
        if (temp_v1_2 < 0) {
            var_a2 += temp_v1_2;
            M2C_FIELD(temp_s0, s16 *, 0x7A) = 1;
            M2C_FIELD(temp_s1, s32 *, 0) = 3;
        }
        transformVector(0.0f, 0.0f, (f32) var_a2, &sp[0], (u8 *)temp_s0 + 0x34);
        M2C_FIELD(temp_s0, f32 *, 0x24) = M2C_FIELD(temp_s0, f32 *, 0x24) + sp[0];
        M2C_FIELD(temp_s0, f32 *, 0x28) = M2C_FIELD(temp_s0, f32 *, 0x28) + sp[1];
        M2C_FIELD(temp_s0, f32 *, 0x2C) = M2C_FIELD(temp_s0, f32 *, 0x2C) + sp[2];
        break;
    }
}
