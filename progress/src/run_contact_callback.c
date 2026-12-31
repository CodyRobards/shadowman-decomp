extern s32 gEffectContactOwner;

/**
 * Runs an effect/object's contact callback: the function pointer at
 * *(contact+0xC)+0x20, if non-NULL. contactOwner is first stored in
 * gEffectContactOwner so the callback can tell who made contact, and
 * the callback is skipped while the object's state at +0x16 is 0x10
 * (retiring). Called from the plane/effect contact handlers.
 */
void run_contact_callback(s32 contactOwner, void *contact) {
    void (*callback)(void *);

    callback = *(void (**)(void *))((s8 *)*(void **)((s8 *)contact + 0xC) + 0x20);
    if (callback != NULL) {
        gEffectContactOwner = contactOwner;
        if (*(s16 *)((s8 *)contact + 0x16) != 0x10) {
            callback(contact);
        }
    }
}
