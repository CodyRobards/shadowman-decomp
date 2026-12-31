s32 flag_is_set(s32 flagIndex);

/**
 * Returns true when story flag 0x41 is clear. A table predicate sitting
 * between the level-9 and other-level lift predicates for flags 0x40
 * and 0x42, but without their lift-step check.
 */
s32 is_flag41_clear(void) {
    return flag_is_set(0x41) == 0;
}
