/**
 * Returns an effect's draw scale from its life fields (remaining at +0x30,
 * total at +0x2C; remainingLife counts down to zero in tick_effect_owner).
 * It is 0 when no life remains and baseScale once remainingLife drops to
 * totalLife*scaleInFraction. Above that threshold -- the first part of the
 * effect's life -- it scales in: baseScale times a ROM constant minus
 * lifeAboveThreshold/lifeRampSpan (or minus lifeAboveThreshold raw when
 * the span is zero). The ROM constants at 0x2162C0/0x2162C4 live in an
 * unmapped segment and are kept as absolute addresses to preserve the match.
 */
f32 compute_life_scale(void *effect, f32 baseScale, f32 scaleInFraction) {
    f32 remainingLife, totalLife, thresholdLife, lifeRampSpan, lifeAboveThreshold;
    remainingLife = *(f32 *)((char *)effect + 0x30);
    if (remainingLife == 0.0f) {
        return 0.0f;
    }
    totalLife = *(f32 *)((char *)effect + 0x2C);
    thresholdLife = totalLife * scaleInFraction;
    if (thresholdLife <= remainingLife) {
        lifeAboveThreshold = remainingLife - thresholdLife;
        lifeRampSpan = totalLife - thresholdLife;
        if (lifeRampSpan != 0.0f) {
            return baseScale * (*(f32 *)0x2162C0 - (lifeAboveThreshold / lifeRampSpan));
        }
        return baseScale * (*(f32 *)0x2162C4 - lifeAboveThreshold);
    }
    return baseScale;
}
