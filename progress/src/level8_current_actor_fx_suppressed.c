extern s32 D_800458F0[2];
extern s32 gLevelId;
/**
 * Returns 1 when effects for the current actor are suppressed on level 8: the shared sound/effect
 * suppression flag at D_800458F0 is 1 and the current actor index (the following word,
 * gCurrentActorIndex at 0x800458F4) is 15 or 16. Callers skip spawning/playing the effect when this is
 * nonzero. The two words are read through the D_800458F0 array because the target keeps its base
 * address and reads the second word at offset 4.
 */
s32 level8_current_actor_fx_suppressed(void)
{
    if (D_800458F0[0] == 1 && gLevelId == 8) {
        if ((u32)(D_800458F0[1] - 15) < 2)
            return 1;
    }
    return 0;
}
