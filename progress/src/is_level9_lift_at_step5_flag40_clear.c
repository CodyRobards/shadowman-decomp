extern s32 gLiftDropSteps9;
s32 flag_is_set(s32);
/**
 * Level-9 lift-drop predicate called through a table: returns true only when the level-9 lift step
 * counter has reached its final value 5 and story flag 0x40 is clear. Its counterpart for other levels
 * uses the other step counter and flag 0x42.
 */
s32 is_level9_lift_at_step5_flag40_clear(void) {
    if (gLiftDropSteps9 != 5) {
        return 0;
    }
    return flag_is_set(0x40) == 0;
}

