typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0x24]; Vec pos; } EffectSource;
typedef struct {
    u8 pad0[0x10]; EffectSource *source; u8 pad14[0x24]; f32 f38; u8 pad3C[0xC]; u8 r; u8 g; u8 b; u8 pad4B[3];
    s16 field4E; u8 flags; u8 pad51[3]; Vec pos; Vec origin;
} CappedEffect;
extern u32 gCappedEffectCount;
CappedEffect *spawn_effect_at(Vec *, Vec *, void *, s32, s32, s32);

/**
 * Spawns one effect at the given spawn position and direction, capped at
 * five concurrently active instances of this kind. On success the effect
 * remembers its source, its origin is taken from the source's position (or,
 * with no source, from its own position pushed along the direction by the
 * constant at 0x2164E0), its float at +0x38 is set from the constant at
 * 0x2164E4, its colour bytes are set to white (0xFF), flag bit 0 is set and
 * the active count is incremented. Returns NULL when the cap is reached or
 * the spawn fails.
 */
CappedEffect *try_spawn_capped_effect(Vec *pos, Vec *dir, EffectSource *source, void *def, s32 flags) {
    CappedEffect *effect;
    u8 savedFlags;

    if (gCappedEffectCount >= 5) {
        return NULL;
    }
    effect = spawn_effect_at(pos, dir, def, flags, 0, 0);
    if (effect != NULL) {
        effect->field4E = 0;
        effect->source = source;
        if (source != NULL) {
            effect->origin = source->pos;
        } else {
            effect->origin = effect->pos;
            effect->origin.x += dir->x * *(f32 *)0x2164E0;
            effect->origin.y += dir->y * *(f32 *)0x2164E0;
            effect->origin.z += dir->z * *(f32 *)0x2164E0;
        }
        savedFlags = effect->flags;
        effect->f38 = *(f32 *)0x2164E4;
        effect->r = 0xFF;
        effect->g = 0xFF;
        effect->b = 0xFF;
        effect->flags = savedFlags | 1;
        gCappedEffectCount++;
    }
    return effect;
}
