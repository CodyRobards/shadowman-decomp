#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/**
 * Walks a linked list of objects (next pointer at +0x00) and calls
 * `callback` on each object whose flag word at +0x18 shares any bit with
 * `flagMask`. The next pointer is saved before the callback runs, so a
 * callback may safely unlink its object. Used by the flagged-object
 * dispatchers (menu, sounds, model activation) over the object lists.
 */
void invoke_callback_on_flagged_objects(void *firstObject, s32 flagMask, M2C_UNK (*callback)(void *)) {
    FlaggedCallbackObject *nextObject;
    FlaggedCallbackObject *currentObject;

    currentObject = (FlaggedCallbackObject *)firstObject;
    if (currentObject != NULL) {
        do {
            nextObject = currentObject->next;
            if (currentObject->flags & flagMask) {
                callback(currentObject);
            }
            currentObject = nextObject;
        } while (currentObject != NULL);
    }
}
