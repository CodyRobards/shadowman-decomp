typedef struct TransitionPosition {
    f32 x;
    f32 y;
    f32 z;
} TransitionPosition;

/* Object the entry points at: only its position at +0x24 is used
 * here, as in start_actor_transition. */
typedef struct TransitionEntryObject {
    u8 pad00[0x24];
    TransitionPosition position;
} TransitionEntryObject;

/* Entry reached through a pointer/table (no direct callers found):
 * points at its object at +8 and carries a type id at +0x14. */
typedef struct AreaTransitionEntry {
    u8 pad00[8];
    TransitionEntryObject *object;
    u8 pad0C[8];
    u16 typeId;
} AreaTransitionEntry;

extern TransitionPosition gTransitionCenter;
extern f32 gTransitionDir;

/**
 * Arm the area-transition wipe from this entry: for entries whose
 * type id at +0x14 is 0x27 or 0x28, copy the pointed-to object's
 * position into gTransitionCenter and set gTransitionDir from the
 * ROM constant at 0x217F50. update_area_transition then grows or
 * shrinks the wipe radius around that center by gTransitionDir.
 */
void set_area_transition_center_from_entry(AreaTransitionEntry *entry) {
    TransitionEntryObject *object;

    if ((u32)(entry->typeId - 0x27) < 2U) {
        object = entry->object;
        gTransitionCenter = object->position;
        gTransitionDir = *(f32 *)0x217F50;
    }
}
