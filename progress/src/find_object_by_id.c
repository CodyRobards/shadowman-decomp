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

void *find_object_by_id(s32 unused, s32 id)
{
    Link33 *link = *gObjectList;
    Object33 *object;
    Position33 *destination = &gLevelOrigin;
    if (link->next) {
        do {
            object = link->object;
            if (*object->id == id) {
                gLevelOrigin = object->position;
                return object;
            }
            link = link->next;
        } while (link->next);
    }
    return 0;
}
