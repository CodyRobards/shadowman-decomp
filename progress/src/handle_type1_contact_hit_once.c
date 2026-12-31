/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

M2C_UNK play_sound_by_index(void *, M2C_UNK);             /* extern */
M2C_UNK record_contact_hit(s32, void *, void *);         /* extern */

/**
 * Handles a type-1 contact for an effect once: if bit 2 of the effect's flags byte at +0x50 is clear,
 * it records a hit on the contacted object's hit effect (the word at contactedObject+0x6C, where
 * contactedObject is contactingEffect+8), plays sound 0x1F at the effect, and sets that bit so it is
 * not repeated.
 */
void handle_type1_contact_hit_once(void *effect, s32 contactType, void *contactingEffect) {
    void *contactedObject;

    if ((contactType == 1) && !(M2C_FIELD(effect, u8 *, 0x50) & 4)) {
        contactedObject = M2C_FIELD(contactingEffect, void **, 8);
        record_contact_hit(M2C_FIELD(contactedObject, s32 *, 0x6C), contactedObject, effect);
        play_sound_by_index(effect, 0x1F);
        M2C_FIELD(effect, u8 *, 0x50) = (u8) (M2C_FIELD(effect, u8 *, 0x50) | 4);
    }
}

