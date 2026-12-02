f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
s32 func_8029834C(f32 *, f32 *);
void *func_80299D50(s32, s32, s32, f32, f32, s32);
extern s32 D_80036B1C;

typedef struct { unsigned char pad_0[84]; unsigned int field_54; unsigned int field_58; unsigned int field_5C; } __repair_record_arg0;
void func_802B5A60(void *arg0) {
    f32 sp18[3];
    f32 sp28[3];
    f32 temp_fs0;
    s32 i;
    s32 j;
    f32 f0 = *(f32 *)0x216AE0;
    f32 f1 = *(f32 *)0x216AE4;
    f32 f2 = *(f32 *)0x216AE8;
    f32 f3;
    u32 *temp;

    for (i = 0U; i < 4U; i++) {
        temp = (u32 *)&sp28[0];
        *temp = ((__repair_record_arg0*)arg0)->field_54;
        *(u32 *)&sp28[1] = ((__repair_record_arg0*)arg0)->field_58;
        *(u32 *)&sp28[2] = ((__repair_record_arg0*)arg0)->field_5C;
        do { sp28[0] += func_8022EBE8(f0);
        sp28[1] += func_8022EBE8(f0);
        sp28[2] += func_8022EBE8(f0);
        temp_fs0 = func_8022EC3C(*(f32 *)0x216AEC) + f1;
        f3 = func_8022EC3C(*(f32 *)0x216AF0) + f2;
        func_80299D50(0x46, sp28, &D_80036B1C, temp_fs0, f3, 1); } while (0);
    }
    f0 = *(f32 *)0x216AF4;
    for (j = 0U; j < 0x20U; j++) {
        sp18[0] = func_8022EBE8(f0);
        sp18[1] = func_8022EBE8(f0);
        sp18[2] = func_8022EBE8(f0);
        func_8029834C((s8 *)arg0 + 0x54, sp18);
    }
}
