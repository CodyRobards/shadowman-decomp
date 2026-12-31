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

s32 apply_weapon_model(u8, u8 *, s32);

/**
 * Ticks one weapon-model sequence: increments the frame counter at state+0x4E and reads the current
 * entry byte of the sequence table (arg1 plus the index at +0x52) as its duration. A zero byte ends
 * the sequence (state+0x54 is cleared and it returns). When the counter passes the entry byte, it
 * resets the counter, advances the table index, toggles flag bit 0 at +0x50, and applies the weapon
 * model chosen by the toggled flags (byte at +0x56 when the flags reach zero, otherwise +0x57); the
 * extra table/counter arguments to apply_weapon_model are ignored by the callee. Called by
 * update_weapon_model_seq
 */
void advance_weapon_model_sequence(void *state, s32 sequenceTable) {
    s32 counter;
    u16 oldFlags;
    u16 unusedVar;
    u8 *tableEntry;
    u8 weaponIndex;

    counter = M2C_FIELD(state, u16 *, 0x4E) + 1;
    tableEntry = sequenceTable + M2C_FIELD(state, s16 *, 0x52);
    M2C_FIELD(state, u16 *, 0x4E) = counter;
    if (*tableEntry == 0) {
        M2C_FIELD(state, s16 *, 0x54) = 0;
        return;
    }
    if ((s32) *tableEntry < (s16) counter) {
        oldFlags = M2C_FIELD(state, u16 *, 0x50);
        M2C_FIELD(state, u16 *, 0x4E) = 0U;
        M2C_FIELD(state, s16 *, 0x52) = (s16) ((u16) M2C_FIELD(state, s16 *, 0x52) + 1);
        M2C_FIELD(state, u16 *, 0x50) = (oldFlags & 1) ? (oldFlags & 0xFFFE) : (oldFlags | 1);
        if (M2C_FIELD(state, s16 *, 0x50) == 0) {
            weaponIndex = M2C_FIELD(state, u8 *, 0x56);
        } else {
            weaponIndex = M2C_FIELD(state, u8 *, 0x57);
        }
        apply_weapon_model(weaponIndex, tableEntry, counter);
    }
}
