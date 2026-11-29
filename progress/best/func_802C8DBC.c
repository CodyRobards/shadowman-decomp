#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80239C38(f32 *, f32 *);
extern s32 D_24D44C;
extern s32 D_80044E90;
extern s32 D_800453D8;
extern s32 D_800458C0;
extern f32 D_80074BC0;
extern s32 D_80075568;
extern s32 D_8007BD90;
extern void *D_8007BE7C;
extern f32 D_8007BED0;

void func_802C8DBC(void) {
    void *p8007BE7C;
    s32 *__base_D_80075568;
    s32 *__base_D_800453D8;
    union {
        unsigned char bytes[96];
        struct { f32 value; } view_sp10;
        f32 view_sp14_value;
        struct { unsigned char pad[8]; f32 value; } view_sp18;
        struct { unsigned char pad[16]; f32 value; } view_sp20;
        struct { unsigned char pad[20]; f32 value; } view_sp24;
        struct { unsigned char pad[24]; f32 value; } view_sp28;
        struct { unsigned char pad[32]; f32 value; } view_sp30;
        struct { unsigned char pad[36]; f32 value; } view_sp34;
        struct { unsigned char pad[40]; f32 value; } view_sp38;
        struct { unsigned char pad[48]; f32 value; } view_sp40;
        struct { unsigned char pad[52]; f32 value; } view_sp44;
        struct { unsigned char pad[56]; f32 value; } view_sp48;
        struct { unsigned char pad[60]; f32 value; } view_sp4C;
        struct { unsigned char pad[64]; f32 value; } view_sp50;
        struct { unsigned char pad[68]; f32 value; } view_sp54;
    } m2c_initial_frame;
    f32 temp_a3, temp_fv0, temp_fv0f_2;
    void *temp_a1, *temp_v0;

    m2c_initial_frame.view_sp30.value = 0.0f;
    m2c_initial_frame.view_sp34.value = 0.0f;
    D_80044E90 = 1;
    m2c_initial_frame.view_sp38.value = (*(f32 *)((s8 *)&D_8007BD90 + 4));
    m2c_initial_frame.view_sp20.value = m2c_initial_frame.view_sp30.value;
    m2c_initial_frame.view_sp24.value = m2c_initial_frame.view_sp34.value;
    m2c_initial_frame.view_sp28.value = m2c_initial_frame.view_sp38.value;
    p8007BE7C = D_8007BE7C;
    { void *__fence_p8007BE7C; do { __fence_p8007BE7C = p8007BE7C; } while (0); temp_a1 = (*(void **)((s8 *)(*(void **)((s8 *)__fence_p8007BE7C + 0x88)) + 0xC)); }
    if ((*(s32 *)((s8 *)temp_a1 + 0x1C)) == &D_24D44C) {
        s32 *__base_D_80075568_a1;
        do {
            __base_D_80075568_a1 = &D_80075568;
            p8007BE7C = D_8007BE7C;
            temp_a3 = (*(f32 *)((s8 *)p8007BE7C + 0x18));
            (*(f32 *)((s8 *)__base_D_80075568_a1 + 0x1C)) = (*(f32 *)((s8 *)__base_D_80075568_a1 + 0x1C)) + (*(f32 *)((s8 *)temp_a1 + 0x10)) * D_80074BC0;
        } while (0);
        m2c_initial_frame.view_sp30.value = temp_a3;
        p8007BE7C = D_8007BE7C;
        m2c_initial_frame.view_sp34.value = (*(f32 *)((s8 *)p8007BE7C + 0x1C));
        p8007BE7C = D_8007BE7C;
        m2c_initial_frame.view_sp38.value = (*(f32 *)((s8 *)p8007BE7C + 0x20));
        m2c_initial_frame.view_sp30.value += (*(f32 *)((s8 *)temp_a1 + 0xC)) * D_80074BC0;
        m2c_initial_frame.view_sp34.value += (*(f32 *)((s8 *)temp_a1 + 0x10)) * D_80074BC0;
        D_8007BED0 += (*(f32 *)((s8 *)temp_a1 + 0x10)) * D_80074BC0;
        m2c_initial_frame.view_sp38.value += (*(f32 *)((s8 *)temp_a1 + 0x14)) * D_80074BC0;
        func_80239C38(&m2c_initial_frame.view_sp30.value, &m2c_initial_frame.view_sp40.value);
        m2c_initial_frame.view_sp28.value = (*(f32 *)((s8 *)&D_8007BD90 + 4));
        m2c_initial_frame.view_sp10.value = m2c_initial_frame.view_sp20.value * m2c_initial_frame.view_sp40.value + m2c_initial_frame.view_sp24.value * m2c_initial_frame.view_sp44.value + (*(f32 *)((s8 *)&D_8007BD90 + 4)) * m2c_initial_frame.view_sp48.value;
        (*(f32 *)((s8 *)&m2c_initial_frame.view_sp10.value + 4)) = m2c_initial_frame.view_sp20.value * m2c_initial_frame.view_sp4C.value + m2c_initial_frame.view_sp24.value * m2c_initial_frame.view_sp50.value + (*(f32 *)((s8 *)&D_8007BD90 + 4)) * m2c_initial_frame.view_sp54.value;
        return;
    }
    temp_v0 = D_8007BE7C + 0x34;
    m2c_initial_frame.view_sp10.value = m2c_initial_frame.view_sp20.value * (*(f32 *)((s8 *)D_8007BE7C + 0x34)) + m2c_initial_frame.view_sp24.value * (*(f32 *)((s8 *)temp_v0 + 4)) + m2c_initial_frame.view_sp28.value * (*(f32 *)((s8 *)temp_v0 + 8));
    (*(f32 *)((s8 *)&m2c_initial_frame.view_sp10.value + 4)) = m2c_initial_frame.view_sp20.value * (*(f32 *)((s8 *)temp_v0 + 0xC)) + m2c_initial_frame.view_sp24.value * (*(f32 *)((s8 *)temp_v0 + 0x10)) + m2c_initial_frame.view_sp28.value * (*(f32 *)((s8 *)temp_v0 + 0x14));
    (*(f32 *)((s8 *)&m2c_initial_frame.view_sp10.value + 8)) = m2c_initial_frame.view_sp20.value * (*(f32 *)((s8 *)temp_v0 + 0x18)) + m2c_initial_frame.view_sp24.value * (*(f32 *)((s8 *)temp_v0 + 0x1C)) + m2c_initial_frame.view_sp28.value * (*(f32 *)((s8 *)temp_v0 + 0x20));
    temp_a3 = (*(f32 *)((s8 *)D_8007BE7C + 0x24)) + m2c_initial_frame.view_sp10.value;
    (*(f32 *)((s8 *)__base_D_80075568 + 0x24)) = temp_a3;
    __base_D_800453D8 = &D_800453D8;
    (*(f32 *)((s8 *)__base_D_800453D8 + 0x48)) = temp_a3;
    temp_fv0f_2 = (*(f32 *)((s8 *)D_8007BE7C + 0x28)) + m2c_initial_frame.view_sp14_value - (f32)D_800458C0;
    (*(s32 *)((s8 *)__base_D_80075568 + 0x10)) = 0;
    (*(f32 *)((s8 *)__base_D_80075568 + 0x28)) = temp_fv0f_2;
    (*(f32 *)((s8 *)__base_D_800453D8 + 0x4C)) = temp_fv0f_2;
    temp_fv0 = (*(f32 *)((s8 *)D_8007BE7C + 0x2C)) + m2c_initial_frame.view_sp18.value;
    (*(f32 *)((s8 *)__base_D_80075568 + 0x2C)) = temp_fv0;
    (*(f32 *)((s8 *)__base_D_800453D8 + 0x50)) = temp_fv0;
}
