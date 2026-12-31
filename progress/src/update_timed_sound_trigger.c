static __inline__ u16 __repair_inline(u16 a) { return a; }
extern s32 random_next(u16);
extern void play_sound(s16, s32, s32);
extern u16 D_80052776;
extern s32 gUpdateFlags;

/**
 * Advances a timed sound trigger by the per-frame tick increment at D_80052776, clamping at its
 * interval. When the interval is reached it resets the timer to zero and, with a chance of
 * threshold/255, plays the trigger's sound at its position.
 */
void update_timed_sound_trigger(void *entry) {
    s16 nextElapsed;
    s32 randomValue;
    u16 elapsed;
    u8 *trigger;

    if (gUpdateFlags & 1) {
        trigger = (u8 *)entry + 8;
        elapsed = __repair_inline(*(s16 *)(trigger + 4));
        if (*(s16 *)(trigger + 4) == *(s16 *)(trigger + 6)) {
            *(s16 *)(trigger + 4) = 0;
            randomValue = random_next(elapsed);
            if ((s32) trigger[0xE] >= (randomValue % 255)) {
                play_sound(*(s16 *)(trigger + 0xC), *(s32 *)((u8 *)entry + 8), 0);
            }
        } else {
            nextElapsed = elapsed + D_80052776;
            *(s16 *)(trigger + 4) = nextElapsed;
            if (*(s16 *)(trigger + 6) < nextElapsed) {
                *(s16 *)(trigger + 4) = (s16) *(u16 *)(trigger + 6);
            }
        }
    }
}

