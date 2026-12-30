/* Object whose bounding box is tested: its id at +0xC and the box
 * (min/max float triples) at +0x10 that point_inside_box reads. */
typedef struct AreaBoxObject {
    u8 pad00[0xC];
    s32 objectId;
    f32 bounds[6];
} AreaBoxObject;

/* Entry in the D_8002D498 list: numeric value at +0xC (returned on a
 * match), the kind at +0x10 the caller asks for (3, 4 or 5), and the
 * boxed object at +0x14. Compare find_area_entry_at_camera, which
 * walks the neighbouring D_8002D494 list. */
typedef struct AreaKindEntry {
    u8 pad00[0xC];
    u16 value;
    u16 pad0E;
    s16 kind;
    u16 pad12;
    AreaBoxObject *object;
} AreaKindEntry;

/* Node of that list: next node at +0x0, entry pointer at +0x8. */
typedef struct AreaKindNode {
    struct AreaKindNode *next;
    s32 pad04;
    AreaKindEntry *entry;
} AreaKindNode;

/* Holder whose first word is the list head; D_8002D498 is itself a
 * pointer to one of these (one of several parallel lists at
 * D_8002D490/D_8002D494/D_8002D498). */
typedef struct {
    AreaKindNode *head;
} AreaKindList;

/* Body the box test is centred on: position at +0x24 and the current
 * area id byte at +0x71. positionZBits holds the z float's bits,
 * loaded with lw into $a2 because point_inside_box (a gp32 unit)
 * reads its third argument from $a2 and bit-casts it there. */
typedef struct {
    u8 pad00[0x24];
    f32 x;
    f32 y;
    s32 positionZBits;
    u8 pad30[0x41];
    s8 currentAreaId;
} AreaEntryBody;

extern AreaKindList *D_8002D498;
extern AreaEntryBody *gBody;
extern s32 point_inside_box(f32, f32, s32, void *);

/**
 * Finds the first entry of the given kind in the D_8002D498 list
 * whose object's bounding box contains the body position (with Y
 * raised by the ROM float at 0x101F64) and whose object id matches
 * the body's current area id; returns that entry's value at +0xC.
 * Returns 0xFFFF when the list is absent or no entry matches.
 * Callers (actor updates) pass kinds 3, 4 or 5 and treat 0xFFFF as
 * "no entry here".
 */
u16 find_entry_at_body_by_kind(u16 entryKind)
{
    AreaKindNode *node;

    if (D_8002D498 != 0) {
        node = D_8002D498->head;
        if (node != 0) {
            f32 bodyYRaise = *((f32 *)0x101F64);
            AreaKindEntry *entry = (AreaKindEntry *)node->entry;
            while (1) {
                if ((entry != 0) && (entry->kind == entryKind)) {
                    AreaBoxObject *object = entry->object;
                    AreaEntryBody *body = gBody;
                    if (object->objectId == body->currentAreaId) {
                        if (point_inside_box(body->x, body->y + bodyYRaise,
                                             body->positionZBits, object->bounds)) {
                            return entry->value;
                        }
                    }
                }
                node = node->next;
                if (node == 0) {
                    break;
                }
                entry = node->entry;
            }
        }
    }
    return 0xFFFF;
}
