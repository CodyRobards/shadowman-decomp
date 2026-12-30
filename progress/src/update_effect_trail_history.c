void update_effect(void);
void steer_velocity_toward_camera(void *, u32);
void free_effect_trail_and_finish(void *);
extern f32 gEffectDelta;

typedef struct { s32 w[3]; } vec3w;

/**
 * Per-frame update for a trail effect: calls update_effect, steers the effect velocity toward the
 * camera, and advances the float at +0x8C by the float at +0x98 times the effect delta. If the trail
 * block at +0xC is present, shifts its two 32-entry vec3 histories (position base at trail+0x20,
 * velocity base at trail+0x24) back by one entry, stores the current position (+0x54) and velocity
 * (+0x6C) as the newest entries, and increments the history count capped at 0x20. Finally counts down
 * the life timer at +0x30 and, once it reaches zero, frees the trail block and finishes the effect.
 */
void update_effect_trail_history(void *effect) {
    u32 *trailState;
    s32 entriesToShift;
    s32 trailOffset;
    u8 *historyEntry;
    u32 historyCount;

    do { trailState = *(u32 **)((u8 *)effect + 0xC);
    update_effect();
    steer_velocity_toward_camera(effect, 0x3F7FC3B5);
    *(f32 *)((u8 *)effect + 0x8C) = *(f32 *)((u8 *)effect + 0x8C) + *(f32 *)((u8 *)effect + 0x98) * gEffectDelta; } while (0);
    if (trailState != NULL) {
        entriesToShift = 0x1F;
        trailOffset = 0x174;
        do {
            historyEntry = (u8 *)(trailOffset + *(u32 *)(*(u8 **)((u8 *)trailState + 0x20)));
            *(vec3w *)historyEntry = *(vec3w *)(historyEntry - 12);
            entriesToShift -= 1;
            historyEntry = (u8 *)(trailOffset + *(u32 *)(*(u8 **)((u8 *)trailState + 0x20) + 4));
            *(vec3w *)historyEntry = *(vec3w *)(historyEntry - 12);
            trailOffset -= 12;
        } while (entriesToShift != 0);
        *(vec3w *)*(u8 **)(*(u8 **)((u8 *)trailState + 0x20)) = *(vec3w *)((u8 *)effect + 0x54);
        *(vec3w *)*(u8 **)(*(u8 **)((u8 *)trailState + 0x20) + 4) = *(vec3w *)((u8 *)effect + 0x6C);
        historyCount = trailState[0] + 1;
        trailState[0] = historyCount;
        if (historyCount >= 0x21U) {
            trailState[0] = 0x20U;
        }
    }
    *(f32 *)((u8 *)effect + 0x30) = *(f32 *)((u8 *)effect + 0x30) - gEffectDelta;
    if (*(f32 *)((u8 *)effect + 0x30) <= 0.0f) {
        *(f32 *)((u8 *)effect + 0x30) = 0.0f;
    }
    if (*(f32 *)((u8 *)effect + 0x30) <= 0.0f) {
        free_effect_trail_and_finish(effect);
    }
}

