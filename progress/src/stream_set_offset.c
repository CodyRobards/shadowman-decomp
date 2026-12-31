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

void *find_overlay_entry_for_page(u32);                           /* extern */

/**
 * Stores sourceOffset into the +0xC word of the TLB page-group node covering targetAddress (page =
 * targetAddress >> 12, found via find_overlay_entry_for_page). Callers in load_archive_entry,
 * init_audio_system and update_music use it to register a stream source for a freshly loaded buffer.
 */
void stream_set_offset(u32 targetAddress, s32 sourceOffset) {
    M2C_FIELD(find_overlay_entry_for_page(targetAddress >> 0xC), s32 *, 0xC) = sourceOffset;
}

