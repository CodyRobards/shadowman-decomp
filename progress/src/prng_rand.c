typedef struct { u8 pad[0x2750]; u32 seed; } RandState;

/**
 * Advances the game's linear congruential PRNG stored at the fixed address 0x80050000 (seed =
 * seed*0x4E6D + 0x3039) and returns a 15-bit value, (seed >> 16) & 0x7FFF. Used by
 * refresh_body_variant and other gameplay randomness.
 */
s32 prng_rand(void) {
    RandState *state = (RandState *)0x80050000;
    u32 nextSeed;

    nextSeed = (state->seed * 0x4E6D) + 0x3039;
    state->seed = nextSeed;
    return (nextSeed >> 0x10) & 0x7FFF;
}
