extern s32 gActorSlots[];
extern char D_2C4380[];
extern s32 gFlaggedObjectFound;
void for_each_object(void *);

s32 camera_object_scan_is_clear(void) {
    if (gActorSlots[3] == 0 && gActorSlots[7] == 0) {
        gFlaggedObjectFound = 0;
        for_each_object(D_2C4380);
        return gFlaggedObjectFound == 0;
    }
    return 0;
}

