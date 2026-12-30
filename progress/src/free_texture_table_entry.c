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

M2C_UNK update_texture_table_pointers(void *, M2C_UNK);             /* extern */
M2C_UNK free_texture_heap_slots_for_owner(s32);                         /* extern */

void free_texture_table_entry(void *arg0) {
    u16 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u16 *, 6);
    if (!(temp_v1 & 1)) {
        if ((temp_v1 & 2)) {
            free_texture_heap_slots_for_owner(M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 8));
            update_texture_table_pointers(arg0, 0);
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFD);
        }
    }
}

