extern s32 gActorSlots[];
extern char D_2C4380[];
extern s32 gFlaggedObjectFound;
void for_each_object(void *);

/**
 * Scan the active team's objects for one the camera must avoid, but only when actor slots 3 and 7 are
 * both empty. The callback at D_2C4380 (note_object_for_camera_scan) sets gFlaggedObjectFound when it
 * sees such an object; this returns 1 only when neither slot is in use and the scan found nothing, and
 * 0 otherwise.
 */
s32 camera_object_scan_is_clear(void) {
    if (gActorSlots[3] == 0 && gActorSlots[7] == 0) {
        gFlaggedObjectFound = 0;
        for_each_object(D_2C4380);
        return gFlaggedObjectFound == 0;
    }
    return 0;
}

