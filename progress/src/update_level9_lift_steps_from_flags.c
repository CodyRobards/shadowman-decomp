s32 flag_is_set(s32);
extern s32 gLiftDropSteps9;

/**
 * Rebuilds the level 9 lift drop step count (0-5) from story flags
 * 0x90-0x94: the highest set flag wins, so flag 0x94 means 5 steps.
 * Inverse of apply_level9_lift_step_flags, which writes the flags back
 * from the count. Called during stage setup in reset_zone_and_object_counts_and_stage_from_flags.
 */
void update_level9_lift_steps_from_flags(void) {
    gLiftDropSteps9 = 0;
    if (flag_is_set(0x94)) {
        gLiftDropSteps9 = 5;
    } else if (flag_is_set(0x93)) {
        gLiftDropSteps9 = 4;
    } else if (flag_is_set(0x92)) {
        gLiftDropSteps9 = 3;
    } else if (flag_is_set(0x91)) {
        gLiftDropSteps9 = 2;
    } else if (flag_is_set(0x90)) {
        gLiftDropSteps9 = 1;
    }
}
