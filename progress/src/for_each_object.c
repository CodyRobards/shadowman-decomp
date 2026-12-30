extern s32 gActiveModelId;
extern s32 *gExtraObjectListIds;
extern void **gTeamListHeads;

/**
 * Walks the active team's object list (list head gTeamListHeads[gActiveModelId],
 * next pointer at +0), calling callback(object, linkedObject) for each object
 * whose linked pointer at +8 is non-NULL, then repeats over the extra lists
 * listed for the team in gExtraObjectListIds (8 ids per team, terminated by -1),
 * this time only calling back when the linked object's flags word at +0x7E has
 * bit 0x20 set.
 */
void for_each_object(void (*callback)(void *, void *)) {
    void *object;
    s32 *extraListIds;
    void *nextObject;
    void *linkedObject;

    object = *(void **)gTeamListHeads[gActiveModelId];
    while (object != NULL) {
        linkedObject = *(void **)((u8 *)object + 8);
        nextObject = *(void **)object;
        if (linkedObject != NULL) {
            callback(object, linkedObject);
        }
        object = nextObject;
    }
    {
        s32 listIndex;
        extraListIds = gExtraObjectListIds + (gActiveModelId << 3);
        for (listIndex = 0; extraListIds[listIndex] != -1; listIndex++) {
            object = *(void **)gTeamListHeads[extraListIds[listIndex]];
            while (object != NULL) {
                linkedObject = *(void **)((u8 *)object + 8);
                nextObject = *(void **)object;
                if (linkedObject != NULL && (*(u16 *)((u8 *)linkedObject + 0x7E) & 0x20)) {
                    callback(object, linkedObject);
                }
                object = nextObject;
            }
        }
    }
}
