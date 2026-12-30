s32 start_screen_fade(s32, s32, s32, s32, s32);
void *spawn_particle(s32 *, s32, s32 *);
extern s32 gParticleVelBase;
extern s32 D_80036C00;
extern s32 gCamera;
extern void *D_8007BAE4;
extern s8 gFreezeUpdates;
typedef struct { s32 a; s32 b; s32 c; } Words3;

void trigger_collect_entry_effect(s8 arg0) {
    s32 *base;
    u8 *rec;
    f32 f;

    rec = spawn_particle(&gParticleVelBase, 0, &D_80036C00);
    if (rec != NULL) {
        base = &gCamera;
        *(Words3 *)rec = *(Words3 *)&base[9];
        *(s16 *)(rec + 0x70) = -1;
        rec[0x72] = arg0;
        rec[0x73] = 0;
        D_8007BAE4 = rec;
        f = *(f32 *)0x2160E0;
        *(f32 *)(rec + 0x54) = f;
        *(f32 *)(rec + 0x50) = f;
        gFreezeUpdates = 1;
        start_screen_fade(0, 10, 0xFF, 0xFF, 0xFF);
    }
}

