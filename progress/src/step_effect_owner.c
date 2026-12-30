extern char gEffectDelta[];
void point_in_trigger_volume(f32, f32, s32);
void finish_expired_effect(void *);
void update_effect();
extern s32 gEffectFrameTimes;

/**
 * Steps one effect owner for a frame: runs its contact/physics update, applies gravity to its vertical
 * velocity (+0x70) when its current state flag (byte +0x33 of the state entry) allows, and probes the
 * trigger volume at its position. It then counts down the lifetime at +0x30 by the frame delta, clamps
 * it at zero, and finishes the effect once the lifetime expires.
 */
void step_effect_owner(void *owner) {
    f32 remainingLife;
    void *effectClass;

    update_effect();
    effectClass = *(void **)((s8 *)owner + 8);
    if (*(u8 *)(((*(s32 *)((s8 *)owner + 0x44) * 0x50) + *(s32 *)((s8 *)effectClass + 8))+0x33) & 1) {
        *(f32 *)((s8 *)owner + 0x70) = *(f32 *)((s8 *)owner + 0x70) - (*(f32 *)((s8 *)&gEffectDelta) * *(f32 *)0x216960);
    }
    point_in_trigger_volume(*(f32 *)((s8 *)owner + 0x54), *(f32 *)((s8 *)owner + 0x58), *(s32 *)((s8 *)owner + 0x5C));
    remainingLife = *(f32 *)((s8 *)owner + 0x30) - *(f32 *)((s8 *)&gEffectDelta);
    *(f32 *)((s8 *)owner + 0x30) = remainingLife;
    if (remainingLife <= 0.0f) {
        *(f32 *)((s8 *)owner + 0x30) = 0.0f;
    }
    if (*(f32 *)((s8 *)owner + 0x30) <= 0.0f) {
        finish_expired_effect(owner);
    }
}

