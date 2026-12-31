/**
 * Appends one entry pointer to a candidate list and bumps the entry count. Callers build a weighted
 * list by appending the same entry several times, then pick one at random from it.
 */
void append_candidate_entry(s32 entries, s32 entry, u16 *count) {
    ((s32 *)entries)[*count] = entry;
    *count = *count + 1;
}
