s32 start_motion(void *, void *, s32, s32, s32, s32);
extern ObjTypeTableEntry gObjectTypeTable[];

/**
 * Runs one object-type motion script step. It looks up the step's entry in
 * gObjectTypeTable, stores the step's motion-data word into its motion
 * state (+0x34, the base start_motion uses for its texture-entry table),
 * clears all three motion slots (-1), then starts the step's motion in
 * slot 2 at frame 0xA. Returns the next script step (step + 1).
 */
ObjTypeMotionStep *run_object_type_motion_step(ObjTypeMotionStep *step) {
    gObjectTypeTable[step->objectTypeIndex].motionState->motionData = step->motionData;
    gObjectTypeTable[step->objectTypeIndex].motionState->slot2Motion = -1;
    gObjectTypeTable[step->objectTypeIndex].motionState->slot1Motion = -1;
    gObjectTypeTable[step->objectTypeIndex].motionState->slot0Motion = -1;
    start_motion(gObjectTypeTable[step->objectTypeIndex].object, gObjectTypeTable[step->objectTypeIndex].motionState, step->motionId, 0xA, step->motionArg, 2);
    return step + 1;
}
