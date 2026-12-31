/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK run_contact_callback(void *, void *);              /* extern */
M2C_UNK record_contact_hit(s32, void *, void *);         /* extern */

/**
 * Dispatches a contact event for the subject effect: type 1 records a contact hit on the contacted
 * object's hit effect and clears the subject's +0x30 field; type 2 runs the contacting effect's
 * callback (if subject byte +0x51 is 1) and clears +0x30; any other type sets bit 4 of the subject's
 * byte at +0x50.
 */
void handle_contact_event(void *subject, s32 contactType, void *contactingEffect) {
    void *contactedObject;

    if (contactType == 1) {
        contactedObject = M2C_FIELD(contactingEffect, void **, 8);
        record_contact_hit(M2C_FIELD(contactedObject, s32 *, 0x6C), contactedObject, subject);
        M2C_FIELD(subject, s32 *, 0x30) = 0;
        return;
    }
    if (contactType == 2) {
        if (M2C_FIELD(subject, s8 *, 0x51) == 1) {
            run_contact_callback(subject, contactingEffect);
            M2C_FIELD(subject, s32 *, 0x30) = 0;
        }
    } else {
        M2C_FIELD(subject, u8 *, 0x50) = (u8) (M2C_FIELD(subject, u8 *, 0x50) | 4);
    }
}

