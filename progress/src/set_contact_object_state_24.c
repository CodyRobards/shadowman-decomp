#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/* Camera-contact object (the `object` of a gContacts slot, see
 * notify_first_camera_contact_object): pointer to its behaviour-state
 * word at +0x6C, flags word at +0x7E (bit 0x100 marks a sweep contact),
 * sub-object at +0x88. */
struct CameraContactObject {
    char pad00[0x6C];
    s32 *behaviourState;
    char pad70[0xE];
    u16 flags;
    char pad80[8];
    void *subObject;
};

/**
 * Set a camera-contact object's behaviour state to 24 (through the
 * state pointer at +0x6C). Called by notify_first_camera_contact_object
 * on the first contacted object flagged for a camera sweep.
 */
void set_contact_object_state_24(struct CameraContactObject *contactObject) {
    *contactObject->behaviourState = 24;
}
