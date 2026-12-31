typedef struct { s32 x, y, z; } Position33;
typedef struct {
    char pad0[0x24];
    Position33 position;
    char pad30[0x3C];
    s32 *id;
} Object33;
typedef struct Link33 Link33;
struct Link33 {
    Link33 *next;
    void *unused;
    Object33 *object;
};
extern Link33 **gObjectList;
extern Position33 gLevelOrigin;

/**
 * Walks the gObjectList linked list comparing each object's id against id; on a match it copies that
 * object's position (at +0x24) into gLevelOrigin and returns the object, otherwise returns null. The
 * first argument is ignored by the target code (callers pass gObjectList).
 */
void *find_object_by_id(s32 unused, s32 id)
{
    Link33 *listLink = *gObjectList;
    Object33 *object;
    Position33 *destination = &gLevelOrigin;
    if (listLink->next) {
        do {
            object = listLink->object;
            if (*object->id == id) {
                gLevelOrigin = object->position;
                return object;
            }
            listLink = listLink->next;
        } while (listLink->next);
    }
    return 0;
}
