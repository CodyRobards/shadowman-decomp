typedef struct LinkedState {
    s32 state;
    s32 pad4[3];
    s32 valueAt10;
    u8 gate14;
    u8 pad15[3];
    u32 flags18;
} LinkedState;
typedef struct LinkedObject {
    u8 pad0[0x68];
    s32 spawnKind68;
    LinkedState *linkedState;
} LinkedObject;
typedef struct PlacedObject {
    u8 pad0[8];
    LinkedObject *linkedObject;
    u8 padC[8];
    s16 objectId14;
} PlacedObject;
void set_level_spawn_arg_at(void *, s32);
void set_object_spawn_arg(void *, s32);
void play_sound(s32, void *, s32);

/**
 * Advances a triggered linked object's state. When the linked state (reached
 * through the placed object at +8, then +0x6C) has its gate byte at +0x14
 * clear, flag bit 3 (value 8) set at +0x18, and state 1 or 4: unless the
 * state was 4 the word at +0x10 is cleared, the state becomes 13, and spawn
 * arg 2 is recorded -- at the linked state's +4 position when the linked
 * object's word at +0x68 is 0, otherwise at the linked object's own position
 * (+0x24). Finally a sound is played at that position for placed-object ids
 * 0xF7 (sound 0x18A) and 0x175 (sound 0x15E). Dispatched indirectly (no
 * direct callers); a near-identical sibling handler exists at 0x80255F0C.
 */
void advance_linked_object_state(PlacedObject *placedObj) {
    LinkedObject *linkedObj = placedObj->linkedObject;
    LinkedState *linkedState = linkedObj->linkedState;

    if (linkedState->gate14 == 0 && (linkedState->flags18 & 8) && (linkedState->state == 1 || linkedState->state == 4)) {
        if (linkedState->state != 4) {
            linkedState->valueAt10 = 0;
        }
        linkedState->state = 0xD;
        if (linkedObj->spawnKind68 == 0) {
            set_level_spawn_arg_at((u8 *)linkedState + 4, 2);
        } else {
            set_object_spawn_arg(linkedObj, 2);
        }
        switch (placedObj->objectId14) {
        case 0xF7:
            play_sound(0x18A, (u8 *)linkedObj + 0x24, 0);
            break;
        case 0x175:
            play_sound(0x15E, (u8 *)linkedObj + 0x24, 0);
            break;
        }
    }
}
