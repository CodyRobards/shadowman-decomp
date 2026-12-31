s32 play_effect_sound(void *, s32);
s32 run_contact_callback(void *, void *);
s32 record_contact_hit(s32, void *, void *);

/**
 * Handles a contact involving the subject effect, but only when the subject's byte at +0x51 is at
 * least 4. For contact type 1 it records a contact hit on the contacted object's hit effect (at
 * contactedObject+0x6C) and plays effect sound 5, then returns; for type 2 it runs the contacting
 * effect's contact callback. Called through a handler table, like handle_contact_event.
 */
void process_effect_contact(void *subject, s32 contactType, void *contactingEffect) {
    void *contactedObject;

    if (*(s8 *)((u8 *)subject + 0x51) >= 4) {
        if (contactType == 1) {
            contactedObject = *(void **)((u8 *)contactingEffect + 8);
            record_contact_hit(*(s32 *)((u8 *)contactedObject + 0x6C), contactedObject, subject);
            play_effect_sound(subject, 5);
            return;
        }
        if (contactType == 2) {
            run_contact_callback(subject, contactingEffect);
        }
    }
}

