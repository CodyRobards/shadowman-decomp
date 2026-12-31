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

void *find_or_add_texture_entry();                              /* extern */
M2C_UNK ensure_texture_entry_loaded(void *);                      /* extern */

/**
 * Registers a 12-byte object record (id at +0, sub-id at +4) in the texture table: skipped when sub is
 * -1; otherwise find_or_add_texture_entry finds/creates its slot, flag bit 0 is set on the slot when
 * bit 2 was present, ensure_texture_entry_loaded loads/updates and frame-stamps the slot, and the slot
 * index at slot+0x18 is stored back into the object at +6. The caller walks an array of these records
 * (stride 0xC, stops on id 0).
 */
void ensure_obj_registered_in_texture_table(void *obj) {
    u16 slotFlags;
    void *slot;

    if (M2C_FIELD(obj, s16 *, 4) != -1) {
        slot = find_or_add_texture_entry();
        slotFlags = M2C_FIELD(slot, u16 *, 6);
        if (slotFlags & 4) {
            M2C_FIELD(slot, u16 *, 6) = (u16) (slotFlags | 1);
        }
        ensure_texture_entry_loaded(slot);
        M2C_FIELD(obj, u16 *, 6) = (u16) M2C_FIELD(slot, u16 *, 0x18);
    }
}

