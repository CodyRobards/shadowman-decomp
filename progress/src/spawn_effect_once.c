void transform_motion_point(void *, s32, void *, void *);
void *spawn_particle();
extern char gParticleVelBase[];
extern char D_80036C50[];
extern char D_80036C48[];
extern char D_80036C40[];
extern char D_80036C58[];
extern char gCameraMotion[];
extern char D_8007BB30[];

void *spawn_effect_once(u32 arg0, s32 arg1) {
    u8 *temp_v1;
    void *var_s0;
    f32 f;

    temp_v1 = arg1 + D_8007BB30;
    var_s0 = NULL;
    if (*temp_v1 != 1) {
        *temp_v1 = 1;
        switch (arg0) {
            case 2:
                var_s0 = spawn_particle(gParticleVelBase, 0, D_80036C58);
                if (var_s0 != NULL) {
                    f = *(f32 *)0x216228;
                    *(f32 *)((char *)var_s0 + 0x54) = f;
                    *(f32 *)((char *)var_s0 + 0x50) = f;
                }
                break;
            case 1:
                var_s0 = spawn_particle(gParticleVelBase, 0, D_80036C50);
                if (var_s0 != NULL) {
                    f = *(f32 *)0x21622C;
                    *(f32 *)((char *)var_s0 + 0x54) = f;
                    *(f32 *)((char *)var_s0 + 0x50) = f;
                }
                break;
            case 8:
                var_s0 = spawn_particle(gParticleVelBase, 0, D_80036C40);
                if (var_s0 != NULL) {
                    f = *(f32 *)0x21622C;
                    *(f32 *)((char *)var_s0 + 0x54) = f;
                    *(f32 *)((char *)var_s0 + 0x50) = f;
                }
                break;
            case 4:
                var_s0 = spawn_particle(gParticleVelBase, 0, D_80036C48);
                break;
        }
        if (var_s0 != NULL) {
            *((s8 *)var_s0 + 0x73) = 0;
            *(s32 *)((char *)var_s0 + 0x6C) = arg1;
            transform_motion_point(gCameraMotion, arg1, gParticleVelBase, var_s0);
        }
    }
    return var_s0;
}
