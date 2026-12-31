void *find_object_by_id(void *, s32);
extern void *gActiveObject;
extern void *gObjectList;
extern s32 gActiveModel;

/**
 * Walks the gObjectList linked list and, for each entry, takes the object id stored at object+0x6C,
 * looks that object up with find_object_by_id, and publishes it as the active object: the found object
 * goes to gActiveObject and the word at foundObject+0x64 goes to gActiveModel. With several entries
 * the last one wins. Called at the end of the model loader (func_802CF620) after a model file is
 * loaded.
 */
void refresh_active_object_from_object_list(void) {
    s32 *listNode;
    s32 *objectIdPtr;
    void *foundObject;
    s32 modelValue;
    s32 hasNext;

    listNode = *(s32 **)gObjectList;
    if (*listNode != 0) {
        do {
            objectIdPtr = *(s32 **)(*(s32 *)((s8 *)listNode + 8) + 0x6C);
            foundObject = find_object_by_id(gObjectList, *objectIdPtr);
            modelValue = *(s32 *)((s8 *)foundObject + 0x64);
            listNode = *(s32 **)listNode;
            hasNext = *listNode;
            gActiveObject = foundObject;
            gActiveModel = modelValue;
        } while (hasNext != 0);
    }
}

