s32 run_contact_callback(void *, void *);
s32 record_contact_hit(s32, void *, void *);

/**
 * Dispatches an effect contact by type: for type 1, records a contact
 * hit on the contacted object's hit effect (the object at
 * contactingEffect+8, its hit effect at +0x6C) with the subject effect
 * as the contacting effect; for type 2, runs the contacting effect's
 * contact callback for the subject. Unlike process_effect_contact and
 * handle_contact_event it has no subject gate, sound or field clearing.
 * Reached through a handler table.
 */
void dispatch_effect_contact_by_type(void *subject, s32 contactType, void *contactingEffect) {
    void *contactedObject;

    if (contactType == 1) {
        contactedObject = *(void **)((s8 *)contactingEffect + 8);
        record_contact_hit(*(s32 *)((s8 *)contactedObject + 0x6C), contactedObject, subject);
    } else if (contactType == 2) {
        run_contact_callback(subject, contactingEffect);
    }
}
