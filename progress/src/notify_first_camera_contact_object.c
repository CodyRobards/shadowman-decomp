/* Camera-contact object (the `object` of a gContacts slot): the flags
 * word at +0x7E (bit 0x100 marks a sweep contact) and the sub-object
 * pointer at +0x88. */
struct CameraContactObject { char p[0x7E]; u16 flags; char q[8]; void *subObject; };
/* One of the five camera-contact slots of gContacts (from +0x1C):
 * modelData id (-1 ends the scan), the contacted object, its config. */
struct CameraContactSlot { s32 modelData; struct CameraContactObject *object; void *config; };
struct CameraContactSlots { char pad[0x1C]; struct CameraContactSlot slots[5]; };
extern struct CameraContactSlots gContacts;
void set_contact_object_state_24(void *);

/**
 * Notify the first camera-contact object of a sweep hit. Scans the five
 * gContacts slots in order (stopping at the first empty modelData -1);
 * the first slot whose object exists, has a sub-object (+0x88) and the
 * 0x100 flag set gets its behaviour state set to 24, and the scan then
 * stops. Runs at the head of apply_camera_sweep_transform, before the
 * swept camera transform is committed.
 */
void notify_first_camera_contact_object(void) {
    s32 slotIndex;
    struct CameraContactObject *contactObject;
    for (slotIndex = 0; slotIndex < 5; slotIndex++) {
        if (gContacts.slots[slotIndex].modelData == -1) break;
        contactObject = gContacts.slots[slotIndex].object;
        if (contactObject != 0 && contactObject->subObject != 0 && (contactObject->flags & 0x100)) {
            set_contact_object_state_24(contactObject);
            break;
        }
    }
}
