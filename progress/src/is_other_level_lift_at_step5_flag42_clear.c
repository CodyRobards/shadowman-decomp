extern s32 gLiftDropStepsOther;
s32 flag_is_set(s32);
/**
 * Returns true when the other level's lift/drop sequence is at step 5 and flag 0x42 is not set. Used
 * as a predicate for the lift-drop state machine, so callers can skip advancing it in that state.
 */
s32 is_other_level_lift_at_step5_flag42_clear(void) {
    if (gLiftDropStepsOther != 5) {
        return 0;
    }
    return flag_is_set(0x42) == 0;
}

