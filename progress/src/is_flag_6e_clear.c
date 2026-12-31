s32 flag_is_set(s32 flagIndex);

/**
 * Returns true when story flag 0x6E is clear. A table predicate in the
 * same run as is_flag41_clear and is_flag_6c_clear, with no other checks.
 */
s32 is_flag_6e_clear(void) {
    return flag_is_set(0x6E) == 0;
}
