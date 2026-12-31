s32 flag_is_set(s32);
extern s32 gLiftDropStepsOther;

/**
 * Derives gLiftDropStepsOther (0-5) from the story flags: highest set flag among 0x95-0x99 wins,
 * giving 1-5; no flag set leaves 0. Run at level setup alongside the level-9 equivalent (flags
 * 0x90-0x94) so the lift/drop sequence resumes at the saved step.
 */
void init_lift_drop_other_steps_from_flags(void) {
    gLiftDropStepsOther = 0;
    if (flag_is_set(0x99)) {
        gLiftDropStepsOther = 5;
    } else if (flag_is_set(0x98)) {
        gLiftDropStepsOther = 4;
    } else if (flag_is_set(0x97)) {
        gLiftDropStepsOther = 3;
    } else if (flag_is_set(0x96)) {
        gLiftDropStepsOther = 2;
    } else if (flag_is_set(0x95)) {
        gLiftDropStepsOther = 1;
    }
}

