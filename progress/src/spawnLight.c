extern s32 D_80036BDC;
extern char gFlareParticleType[];
void *spawn_particle(s32, s32, char *);

void *spawnLight(s32 arg0, f32 arg1, s8 arg2, s8 arg3, s8 arg4) {
    s32 temp_a1;
    s32 var_a2;
    void *temp_v0;

    temp_v0 = spawn_particle(arg0, 0, gFlareParticleType);
    if (temp_v0 != NULL) {
        *(s8 *)((u8 *)temp_v0 + 0x68) = arg2;
        *(s8 *)((u8 *)temp_v0 + 0x69) = arg3;
        *(s8 *)((u8 *)temp_v0 + 0x6A) = arg4;
        *(s8 *)((u8 *)temp_v0 + 0x73) = 0;
        temp_a1 = D_80036BDC;
        *(f32 *)((u8 *)temp_v0 + 0x4C) = arg1;
        *(s32 *)((u8 *)temp_v0 + 0x54) = 0;
        *(s32 *)((u8 *)temp_v0 + 0x58) = 0;
        var_a2 = temp_a1;
        D_80036BDC = temp_a1 + 1;
        if (temp_a1 < 0) {
            var_a2 = temp_a1 + 7;
        }
        *(f32 *)((u8 *)temp_v0 + 0x5C) = (f32)(temp_a1 - ((var_a2 >> 3) * 8));
    }
    return temp_v0;
}

