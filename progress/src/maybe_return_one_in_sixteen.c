s32 random_next();
/**
 * Chance gate called through a table, like its sibling maybe_return_one_in_two: draws random_next()
 * and returns candidateValue when the low four bits are zero (a 1-in-16 chance), otherwise -1 for none.
 */
s16 maybe_return_one_in_sixteen(s16 candidateValue) {
    if ((random_next() & 0xF) == 0) {
        return candidateValue;
    }
    return -1;
}
