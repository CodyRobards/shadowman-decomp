typedef s32 M2C_UNK;
typedef struct { s32 a, b, c; } Words3;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
s32 func_8025DD7C(void *, M2C_UNK, M2C_UNK, M2C_UNK);
s32 func_80296738(s32);
s32 func_802968C0(M2C_UNK);
s32 func_802A5D00(void *, s32 *);
f32 func_802A65D0(void *, f32, f32);
extern s32 D_8002C834;
void func_802B1A0C(void *arg0) {
    f32 __repair_fzero = 0.0f;
    f32 k_0p95;
    char sp10[0x18];
    char frame_pad[0x40];
    f32 sp28[7];
    s32 sp44;
    s32 sp74[3];
    s8 sp80;
    s32 sp90;
    s32 temp_v0;
    temp_v0 = func_80296738(D_8002C834);
    sp90 = temp_v0;
    k_0p95 = 0.95f;
    if (temp_v0 != 0) {
        *(Words3 *)&sp28[3] = *(Words3 *)((s8 *)arg0 + 0x54);
        sp74[0] = func_802968C0(0x1F);
        sp28[2] = __repair_fzero;
        sp28[0] = __repair_fzero;
        sp74[2] = 0;
        sp74[1] = 0;
        sp80 = 0xFF;
        sp28[1] = *(f32 *)0x216984;
        sp28[6] = func_802A65D0(arg0, 1.0f, k_0p95);
        func_802A5D00(arg0 + 0x6C, &sp44);
        func_8025DD7C(sp10, 2, 6, -1);
    }
}
