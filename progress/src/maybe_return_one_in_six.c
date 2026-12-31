extern s32 randomNext(void);
/**
 * Chance gate: draws randomNext() and returns candidateValue when the draw is divisible by 6 (a 1-in-6
 * chance), otherwise returns -1 (none). Called through a table, like its sibling chance gates that
 * return -1 on a miss.
 */
s16 maybe_return_one_in_six(s16 candidateValue) { s32 randomValue=randomNext(); if (randomValue == (randomValue / 6) * 6) return candidateValue; return -1; }
