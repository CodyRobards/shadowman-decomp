extern s32 gGlobalStage;
void set_flag(s32);

/**
 * Sets the story-progress flags for the current gGlobalStage: the
 * fall-through switch sets flag 0x8A-1 for stage 1 (0x89) up to
 * 0x84 for stage 6, so a later stage also sets all earlier stages'
 * flags. Called by step_timed_state_advance_global_stage when its
 * countdown expires and the stage increments.
 */
void apply_global_stage_flags(void) {
    switch (gGlobalStage) {
    case 6:
        set_flag(0x84);
    case 5:
        set_flag(0x85);
    case 4:
        set_flag(0x86);
    case 3:
        set_flag(0x87);
    case 2:
        set_flag(0x88);
    case 1:
        set_flag(0x89);
    }
}
