extern char gEffectDelta[];
void *allocZeroedBlock(s32, s32, s32, s32);
s32 randomNext();
f32 randomOffset(f32);
f32 randomScaled(f32);
void *spawn_particle(void *, f32 *, s32 *);
extern s32 D_80036CB8;
extern s32 gEffectFrameTimes;

void func_802A2C6C(void *arg0) {
    f32 sp10[3];
    f32 temp_fs0f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    s32 temp_ret;
    void *temp_v0;
    void *temp_v1;

    temp_fv0 = *((f32 *)((char *)arg0 + 0x54)) - *((f32 *)((char *)&gEffectDelta));
    *((f32 *)((char *)arg0 + 0x54)) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        *((f32 *)((char *)arg0 + 0x54)) = 0.0f;
    }
    temp_fs0f = *((f32 *)0x21606C);
    temp_fv0_2 = randomOffset(temp_fs0f);
    sp10[0] = temp_fv0_2;
    if (temp_fv0_2 < 0.0f) {
        sp10[0] = temp_fv0_2 - *((f32 *)0x216070);
    }
    if (sp10[0] > 0.0f) {
        sp10[0] += *((f32 *)0x216074);
    }
    temp_fv0_3 = randomScaled(temp_fs0f);
    sp10[1] = temp_fv0_3;
    if (temp_fv0_3 < 0.0f) {
        sp10[1] = temp_fv0_3 - *((f32 *)0x216078);
    }
    if (sp10[1] > 0.0f) {
        sp10[1] += *((f32 *)0x21607C);
    }
    temp_fv0_4 = randomOffset(temp_fs0f);
    sp10[2] = temp_fv0_4;
    if (temp_fv0_4 < 0.0f) {
        sp10[2] = temp_fv0_4 - *((f32 *)0x216080);
    }
    if (sp10[2] > 0.0f) {
        sp10[2] += *((f32 *)0x216084);
    }
    temp_v0 = spawn_particle(arg0, sp10, &D_80036CB8);
    if (temp_v0 != NULL) {
        temp_fv0_5 = *((f32 *)0x216088);
        *((f32 *)((char *)temp_v0 + 0x50)) = temp_fv0_5;
        *((f32 *)((char *)temp_v0 + 0x54)) = temp_fv0_5;
        temp_ret = randomNext();
        *((s32 *)((char *)temp_v0 + 0x6C)) = temp_ret % 22;
        *((void **)((char *)temp_v0 + 0x44)) = allocZeroedBlock(0xBC, 2, 0, temp_ret / 22);
        *((u8 *)((char *)temp_v0 + 0x72)) = *((u8 *)((char *)temp_v0 + 0x72)) | 8;
        temp_v1 = *((void **)((char *)temp_v0 + 0x44));
        if (temp_v1 != NULL) {
            *((s32 *)((char *)temp_v1 + 4)) = 0;
            *((s32 *)((char *)temp_v1 + 0)) = 0;
        }
    }
}

