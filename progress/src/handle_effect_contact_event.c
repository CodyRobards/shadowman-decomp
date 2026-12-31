s32 play_sound_by_index(void *, s32);
s32 run_contact_callback(void *, void *);
s32 record_contact_hit(s32, void *, void *);

/**
 * Handles a contact event for an effect, dispatched by contactType: type 1 records a hit
 * (record_contact_hit with the word at targetObject+0x6C, where targetObject is the object pointer at
 * contactingEffect+8), and type 2 runs the contact callback (run_contact_callback) and clears the word
 * at effect+0x30. In all cases, if bit 2 of the effect's flags byte at +0x50 is not yet set it plays
 * sound 0x35 via play_sound_by_index and sets that bit, and finally clears the word at effect+0x30.
 * Called through a function pointer, so it has no direct callers.
 */
void handle_effect_contact_event(void *effect, s32 contactType, void *contactingEffect) {
    void *targetObject;

    if (contactType == 1) {
        targetObject = *(void **)((u8 *)contactingEffect + 8);
        record_contact_hit(*(s32 *)((u8 *)targetObject + 0x6C), targetObject, effect);
    } else if (contactType == 2) {
        run_contact_callback(effect, contactingEffect);
        *(s32 *)((u8 *)effect + 0x30) = 0;
    }
    if (!(*(u8 *)((u8 *)effect + 0x50) & 4)) {
        play_sound_by_index(effect, 0x35);
        *(u8 *)((u8 *)effect + 0x50) |= 4;
    }
    *(s32 *)((u8 *)effect + 0x30) = 0;
}

