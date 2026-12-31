s32 random_next();

/**
 * Chance gate called through a table, like its sibling maybe_return_one_in_six: draws random_next() and
 * returns candidateValue on an odd draw (a 1-in-2 chance), otherwise returns -1 for none.
 */
s16 maybe_return_one_in_two(s16 candidateValue) {
    if (random_next() & 1) {
        return candidateValue;
    }
    return -1;
}

