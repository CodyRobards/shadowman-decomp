extern u8 *gBody;
extern u8 gCamera[];
extern u8 *gActor;
extern s32 D_217B0C;
s32 randomNext(void);
void transformVector(f32 a0, f32 a1, f32 a2, f32 *a3, u8 *a4);
f32 clamp_f32_symmetric(f32 a0);
void spawn_effect_at(f32 *a0, f32 *a1, void *a2, s32 a3, s32 a4, s32 a5);

void func_8028E528(void) {
    u8 *__base_D_80075568;
    f32 sp18[3];
    f32 sp28[3];
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fv1;
    s32 temp_v1;
    s32 sixty;
    f32 temp;

    sixty = 60;
    transformVector(0.0f, 0.0f, 90.0f, sp18, gBody + 0x34);
    sp18[0] += *(f32 *)(gBody + 0x24);
    sp18[1] += *(f32 *)(gBody + 0x28) + *(f32 *)0x215528;
    sp18[2] += *(f32 *)(gBody + 0x2C);
    temp_fs0 = (f32)(((s32)((s32)randomNext() % sixty)) + 1);
    temp_v1 = randomNext() % sixty;
    temp_fv1 = *(f32 *)0x21552C;
    temp_fs0_2 = temp_fs0 - temp_fv1;
    __base_D_80075568 = gCamera;
    sp28[0] = (*(f32 *)(__base_D_80075568 + 0x24) - *(f32 *)(gBody + 0x24)) + temp_fs0_2;
    temp = (f32)(temp_v1 + 1) - temp_fv1;
    sp28[1] = ((*(f32 *)(__base_D_80075568 + 0x28) - *(f32 *)(gBody + 0x28)) - *(f32 *)0x215530) + temp;
    sp28[2] = (*(f32 *)(__base_D_80075568 + 0x2C) - *(f32 *)(gBody + 0x2C)) - temp_fs0_2;
    sp28[1] = clamp_f32_symmetric(sp28[1]);
    spawn_effect_at(sp18, sp28, &D_217B0C, 0, 1, gActor[0x40]);
}


