typedef struct TimedEffectModel {
    unsigned char pad_0[8];
    s32 tableBase;
} TimedEffectModel;
typedef struct TimedEffect {
    unsigned char pad_0[8];
    TimedEffectModel *model;
    unsigned char pad_0C[0x30 - 0x0C];
    f32 lifeTimer;
    unsigned char pad_34[0x44 - 0x34];
    s32 tableIndex;
    unsigned char pad_48[0x54 - 0x48];
    f32 positionX;
    f32 positionY;
    s32 positionZBits;
    unsigned char pad_60[0x70 - 0x60];
    f32 alpha;
} TimedEffect;
extern void update_effect(void);
extern void point_in_trigger_volume(f32, f32, void *);
extern void finish_expired_effect(void *);
extern f32 gEffectFrameTimes;

/**
 * Per-frame update for a timed effect: runs update_effect(), then if
 * bit 0 of the flag byte at model-table entry tableIndex (+0x33) is
 * set, fades alpha (+0x70) by frameTimes[1] * *(f32 *)0x216350.
 * Checks the trigger volume at the effect position, ticks
 * lifeTimer (+0x30) down by frameTimes[1] (clamped at 0), and calls
 * finish_expired_effect when the timer reaches zero. The positionZ
 * argument is passed as the raw s32 bits at +0x5C, as in the ROM.
 */
void update_timed_effect(TimedEffect *effect)
{
    TimedEffectModel *model;
    f32 remaining;

    update_effect();
    model = effect->model;
    if (*(u8 *)((s8 *)(effect->tableIndex * 0x50 + model->tableBase) + 0x33) & 1) {
        effect->alpha = effect->alpha - (*(f32 *)((s8 *)&gEffectFrameTimes + 4) * *(f32 *)0x216350);
    }
    point_in_trigger_volume(effect->positionX, effect->positionY, *(void **)((s8 *)effect + 0x5C));
    remaining = effect->lifeTimer - *(f32 *)((s8 *)&gEffectFrameTimes + 4);
    effect->lifeTimer = remaining;
    if (remaining <= 0.0f) {
        effect->lifeTimer = 0.0f;
    }
    if (effect->lifeTimer <= 0.0f) {
        finish_expired_effect(effect);
    }
}
