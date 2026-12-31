extern u32 random_next(void);
/**
 * Chance gate: draws random_next() and returns candidateValue when the draw is divisible by 3 (a 1-in-3
 * chance), otherwise returns -1 (none). Called through a table, like its sibling chance gates
 * maybe_return_one_in_five and maybe_return_one_in_six.
 */
s16 maybe_return_one_in_three(s16 candidateValue) { s32 randomValue=(s32)random_next(); if (randomValue == (randomValue / 3) * 3) return candidateValue; return -1; }
