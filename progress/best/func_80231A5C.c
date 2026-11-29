void func_8023A0DC(f32, f32, f32, f32 *, void *);
extern void *D_8005EA2C;
s32 func_80231A5C(void *arg0) {
    f32 sp18[4];
    f32 sp28[4];
    f32 temp_fv0f, temp_ft0_2, temp_fv1, temp_ft0, temp_ft0f_2;
    register f32 temp_fa0;
    f32 temp_ft0f, temp_fv1f;
    u16 temp_a1_2;
    void *temp_a0, *temp_a1;
    union { void *pointer; s32 value; } storage;
    storage.pointer = *(void **)((char *)arg0 + 0x64);
    temp_fv1f = (f32)*(s16 *)((char *)storage.pointer + 0xC);
    arg0 = arg0 + 0x34;
    temp_a0 = arg0;
    temp_a1 = storage.pointer + 0xC;
    temp_ft0f = (f32)*(s16 *)((char *)temp_a1 + 2);
    temp_ft0 = (f32)*(s16 *)((char *)temp_a1 + 4);
    temp_fa0 = (temp_fv1f * (*(f32 *)((char *)arg0 + 0x34))) +
        (temp_ft0f * (*(f32 *)((char *)temp_a0 + 4))) +
        (temp_ft0 * (*(f32 *)((char *)temp_a0 + 8))) +
        (*(f32 *)((char *)temp_a0 + 0x24));
    (*(f32 *)((char *)sp18 + 4)) =
        (temp_fv1f * (*(f32 *)((char *)temp_a0 + 0xC))) +
        (temp_ft0f * (*(f32 *)((char *)temp_a0 + 0x10))) +
        (temp_ft0 * (*(f32 *)((char *)temp_a0 + 0x14))) +
        (*(f32 *)((char *)temp_a0 + 0x28));
    storage.value = *(u16 *)((char *)storage.pointer + 0x12);
    (*(f32 *)((char *)sp18 + 8)) =
        (temp_fv1f * (*(f32 *)((char *)temp_a0 + 0x18))) +
        (temp_ft0f * (*(f32 *)((char *)temp_a0 + 0x1C))) +
        (temp_ft0 * (*(f32 *)((char *)temp_a0 + 0x20))) +
        (*(f32 *)((char *)temp_a0 + 0x2C));
    sp18[0] = temp_fa0;
    temp_ft0 = (f32)storage.value;
    func_8023A0DC(temp_fa0 - (*(f32 *)((char *)D_8005EA2C + 0)),
        sp18[1] - (*(f32 *)((char *)D_8005EA2C + 4)),
        sp18[2] - (*(f32 *)((char *)D_8005EA2C + 8)),
        sp28, D_8005EA2C + 0x3C);
    storage.value = 1;
    if (!((sp28[2] + temp_ft0) <= 0.0f)) {
        temp_ft0 = temp_ft0 * *(f32 *)0x202294;
        temp_ft0f_2 = fabsf(sp28[0]);
        do { if (!(sp28[2] < (temp_ft0f_2 - temp_ft0))) {
            temp_ft0_2 = temp_ft0 * ((*(f32 *)((char *)D_8005EA2C + 0xCC)) / (*(f32 *)((char *)D_8005EA2C + 0xD0)));
            temp_fv0f = fabsf(sp28[1]);
            storage.value = 1;
            if (!(sp28[2] < (temp_fv0f - temp_ft0_2))) {
                storage.value = 2;
                if (!(sp28[2] < (temp_ft0f_2 + temp_ft0)) &&
                    !(sp28[2] < (temp_fv0f + temp_ft0_2))) storage.value = 4;
            }
        } } while (0);
    }
    return storage.value;
}
