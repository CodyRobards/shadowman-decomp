typedef struct TriggeredState {
    s32 state;
    s32 pad4[3];
    s32 valueAt10;
    u8 gate14;
} TriggeredState;
typedef struct TriggeredObject {
    u8 pad0[0x68];
    s32 spawnKind68;
    TriggeredState *linkedState;
} TriggeredObject;
typedef struct TriggeredPlacedObject {
    u8 pad0[8];
    TriggeredObject *linkedObject;
    u8 padC[8];
    s16 objectId14;
} TriggeredPlacedObject;
void set_level_spawn_arg_at(void *, s32);
void set_object_spawn_arg(void *, s32);
void play_sound(s32, void *, s32);

/**
 * Advances a triggered object's linked state (placed object -> +8 object ->
 * +0x6C state) when the gate byte at +0x14 is clear and the state is 1 or 4.
 * A state of 1 clears the word at +0x10 and becomes 13; a state of 4 keeps
 * that word and becomes 2. Spawn arg 2 is then recorded at the state's +4
 * position when the object's word at +0x68 is 0, otherwise at the object's
 * own position (+0x24). Placed objects with id 0xF7 also play sound 0x18A
 * there. Called by trigger_nearby_type_014f_objects for in-range objects;
 * near-identical sibling handler: advance_linked_object_state.
 */
void advance_triggered_object_state(TriggeredPlacedObject *placedObj) {
    TriggeredObject *linkedObj = placedObj->linkedObject;
    TriggeredState *linkedState = linkedObj->linkedState;

    if (linkedState->gate14 == 0 && (linkedState->state == 1 || linkedState->state == 4)) {
        if (linkedState->state != 4) {
            linkedState->valueAt10 = 0;
        }
        linkedState->state = (linkedState->state == 4) ? 2 : 0xD;
        if (linkedObj->spawnKind68 == 0) {
            set_level_spawn_arg_at((u8 *)linkedState + 4, 2);
        } else {
            set_object_spawn_arg(linkedObj, 2);
        }
        if (placedObj->objectId14 == 0xF7) {
            play_sound(0x18A, (u8 *)linkedObj + 0x24, 0);
        }
    }
}
