extern f32 gEffectDelta;
s32 update_effect();
s32 dispose_expired_effect();

typedef struct { u32 count; s32 idx; struct { f32 dx, dy, dz; } entries[12]; } EffectHistory;
typedef struct {
    u8 pad_0[8];
    u8 *parentTable;
    EffectHistory *history;
    u8 pad_10[32];
    f32 lifetime;
    u8 pad_34[16];
    s32 ownerIndex;
    u8 pad_48[12];
    f32 posX, posY, posZ, phaseTime;
    u8 pad_64[8];
    f32 prevPosX, prevPosY, prevPosZ;
} Effect;

/**
 * Per-frame effect tick. Steps the generic effect update, decays the
 * previous-position Y by the effect delta while the owner's table entry
 * flag bit 0 is set, and advances the phase timer (wrapping to zero past
 * the constant at 0x2169AC). When a history buffer is present, the current
 * position offset from the previous position is pushed into its 12-entry
 * ring buffer (count saturating at 12). Finally the lifetime counts down
 * and is clamped at zero; once it expires the effect is disposed
 * (dispose_expired_effect).
 */
void update_effect_lifetime(Effect *effect) {
    EffectHistory *history = effect->history;
    f32 newPhaseTime;
    f32 newLifetime;

    update_effect();
    if (*(u8 *)(*(s32 *)(effect->parentTable + 8) + effect->ownerIndex * 0x50 + 0x33) & 1) {
        effect->prevPosY = effect->prevPosY - gEffectDelta * *(f32 *)0x2169A8;
    }
    newPhaseTime = effect->phaseTime + gEffectDelta;
    effect->phaseTime = newPhaseTime;
    if (*(f32 *)0x2169AC < newPhaseTime) {
        effect->phaseTime = 0.0f;
    }
    if (history != 0) {
        if (history->idx-- == 0) {
            history->idx = 0xB;
        }
        history->entries[history->idx].dx = effect->posX - effect->prevPosX;
        history->entries[history->idx].dy = effect->posY - effect->prevPosY;
        history->entries[history->idx].dz = effect->posZ - effect->prevPosZ;
        history->count = history->count + 1;
        if (history->count >= 0xD) {
            history->count = 0xC;
        }
    }
    newLifetime = effect->lifetime - gEffectDelta;
    effect->lifetime = newLifetime;
    if (newLifetime <= 0.0f) {
        effect->lifetime = 0.0f;
    }
    if (effect->lifetime <= 0.0f) {
        dispose_expired_effect(effect);
    }
}
