s32 randomNext(void);

/**
 * Chance gate: draws randomNext() and returns candidateValue when the draw is divisible by 5 (a 1-in-5
 * chance), otherwise returns -1 (none). Called through a table, like its sibling chance gates that
 * return -1 on a miss.
 */
s16 maybe_return_one_in_five(s16 candidateValue) {
    s32 randomValue;
    s32 quotient;
    s16 var;

    randomValue = randomNext();
    quotient = randomValue / 5;
    if (randomValue == quotient * 5) {
        return candidateValue;
    }
    return -1;
}
