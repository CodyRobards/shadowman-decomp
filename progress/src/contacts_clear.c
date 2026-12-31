extern s32 gCameraEventFlags;

/* Contact slots inside the block at D_80044FB8 (its first word is read as
 * a nonzero flag by the camera code): five 12-byte entries at +0x1C.
 * `id` is -1 for an empty slot; `object` points at the contacted object,
 * whose byte at +1 bit 0x20 marks a blocking contact. */
typedef struct {
    s32 pad00[7];
    struct {
        s32 id;
        s32 pad04;
        u8 *object;
    } contacts[5];
} ContactSlots;

extern ContactSlots D_80044FB8;

/**
 * Reports whether the camera's contact list is clear to move: true when
 * the camera-event flag bit 0 is already set, or when none of the first
 * five contact slots (stopping at the first empty -1 slot or null object)
 * points at an object with bit 0x20 set in its byte at +1; otherwise false.
 * The camera updates call this before sweeping along the camera path.
 */
s32 contacts_clear(void) {
    s32 i;

    if (gCameraEventFlags & 1) return 1;
    for (i = 0; i < 5; i++) {
        if (D_80044FB8.contacts[i].id == -1) break;
        if (D_80044FB8.contacts[i].object == 0) break;
        if (D_80044FB8.contacts[i].object[1] & 0x20) return 0;
    }
    return 1;
}
