f32 func_8011B7E0(f32, f32);
s32 vec3_normalize();
s32 get_model_frame_count();
void *spawn_particle();
f32 sqrtf(f32);
extern char D_80036C70[];

/**
 * Spawns a spinning effect particle at the given position with the given model, scale and drag,
 * returning NULL if spawn_particle fails. It normalises the direction vector in place and derives the
 * particle's rotation from that direction plus the base rotation (angles via the two-argument helper
 * at func_8011B7E0 scaled by the ROM constant at 0x215F98), sets the frame count as duration/life, and
 * makes it white with flag bit 2 set.
 */
void *spawn_spin_particle(s32 position, void *direction, void *baseRotation, s32 modelId, f32 scale, f32 drag) {
    f32 directionX;
    f32 angleScale;
    f32 frameCount;
    f32 directionZ;
    f32 baseRotationZ;
    void *particle;

    particle = spawn_particle(position, 0, D_80036C70);
    if (particle != NULL) {
        *(s32 *)((s8 *)particle + 0x6C) = modelId;
        *(f32 *)((s8 *)particle + 0x5C) = drag;
        *(s8 *)((s8 *)particle + 0x73) = 0;
        *(s32 *)((s8 *)particle + 0x58) = 0;
        frameCount = (f32) get_model_frame_count(modelId);
        *(f32 *)((s8 *)particle + 0x50) = frameCount;
        *(f32 *)((s8 *)particle + 0x54) = frameCount;
        *(f32 *)((s8 *)particle + 0x4C) = scale;
        vec3_normalize(direction);
        directionX = *(f32 *)((s8 *)direction + 0);
        directionZ = *(f32 *)((s8 *)direction + 8);
        angleScale = *(f32 *)0x215F98;
        *(f32 *)((s8 *)particle + 0x24) = (f32) ((func_8011B7E0(sqrtf((directionX * directionX) + (directionZ * directionZ)), directionX) * angleScale) + *(f32 *)((s8 *)baseRotation + 0));
        *(f32 *)((s8 *)particle + 0x28) = (f32) ((func_8011B7E0(*(f32 *)((s8 *)direction + 0), *(f32 *)((s8 *)direction + 8)) * angleScale) + *(f32 *)((s8 *)baseRotation + 4));
        baseRotationZ = *(f32 *)((s8 *)baseRotation + 8);
        *(f32 *)((s8 *)particle + 0x60) = *(f32 *)0x215F9C;
        *(u8 *)((s8 *)particle + 0x72) |= 4;
        *(u8 *)((s8 *)particle + 0x68) = 0xFF;
        *(u8 *)((s8 *)particle + 0x69) = 0xFF;
        *(u8 *)((s8 *)particle + 0x6A) = 0xFF;
        *(f32 *)((s8 *)particle + 0x2C) = baseRotationZ;
    }
    return particle;
}

