void *spawn_particle();
extern char D_80036D28[];

/**
 * Spawns a particle at the given position/velocity (via spawn_particle with
 * template D_80036D28) and configures it: drag, size (also scale), life
 * (also duration), texture, frame and flags. The ROM defaults at
 * 0x215BC0/0x215BC4 are written to life/duration/scale first (the scale
 * store is volatile) and then overwritten with the caller's values; the
 * texture is likewise first set to 7, then to the caller's texture.
 * Returns the particle, or NULL when the free pool was empty.
 * The value stored at +0x10 (callers pass 80.0f and a smoke constant)
 * has no confirmed field name yet.
 */
void *spawn_configured_particle(void *position, void *velocity, f32 drag, f32 life, f32 size, s32 texture, f32 frame, f32 field10, s32 flags) {
    f32 romLifeDuration;
    f32 romScale;
    void *particle;

    particle = spawn_particle(position, velocity, D_80036D28);
    if (particle != NULL) {
        *(s32 *)((s8 *)particle + 0x6C) = 7;
        *(f32 *)((s8 *)particle + 0x5C) = drag;
        *(f32 *)((s8 *)particle + 0xC) = size;
        romLifeDuration = *(f32 *)0x215BC0;
        romScale = *(f32 *)0x215BC4;
        *(f32 *)((s8 *)particle + 0x10) = field10;
        *(f32 *)((s8 *)particle + 0x58) = frame;
        *(s8 *)((s8 *)particle + 0x72) = (s8) flags;
        *(f32 *)((s8 *)particle + 0x54) = romLifeDuration;
        *(f32 *)((s8 *)particle + 0x50) = romLifeDuration;
        *(volatile f32 *)((s8 *)particle + 0x4C) = romScale;
        *(f32 *)((s8 *)particle + 0x4C) = size;
        *(f32 *)((s8 *)particle + 0x54) = life;
        *(f32 *)((s8 *)particle + 0x50) = life;
        *(s32 *)((s8 *)particle + 0x6C) = texture;
    }
    return particle;
}
