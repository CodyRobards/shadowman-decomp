typedef struct { s32 w[40]; } SweepStateWords;
extern SweepStateWords gSweepState;
extern SweepStateWords gSavedWorldSweepState;
extern char D_24136C[];
extern void for_each_flagged_object(char *);

/**
 * Runs the absolute (world-space) sweep: saves the world-space sweep
 * state in gSweepState into gSavedWorldSweepState, calls the callback
 * at D_24136C (sweep_segment_against_object, the next function in this
 * segment) for every flagged object - it transforms the saved segment
 * into each object's space, tests that object's model, and writes any
 * hit back into the saved world state - then restores gSweepState from
 * the saved copy so the caller's sweep result stands. Called by
 * trace_sweep (trace mode bit 2) and trace_line_of_sight. The 40-word
 * (0xA0-byte) state is copied word by word; D_24136C and the char *
 * callback type are kept as the shared header declares them.
 */
void sweep_flagged_objects(void) {
    gSavedWorldSweepState = gSweepState;
    for_each_flagged_object(D_24136C);
    gSweepState = gSavedWorldSweepState;
}
