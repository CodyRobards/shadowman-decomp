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

M2C_UNK move_node_to_team_list(void *, s32);                 /* extern */
s32 find_zone_object_id_at_position(f32, f32, s32);                   /* extern */

/**
 * Assigns an entry to the zone containing its object's position: reads the position fields at
 * object+0, object+4 and object+8 (object is the pointer at entry+8), calls
 * find_zone_object_id_at_position, and if the returned zone object id is >= 0 calls
 * move_node_to_team_list(entry, zoneObjectId). The third position field and its s32-passed argument
 * are kept as in the matching C -- the target loads it with lw $a2.
 */
void assign_entry_to_zone_at_its_position(void *entry) {
    s32 zoneObjectId;
    void *object;

    object = M2C_FIELD(entry, void **, 8);
    zoneObjectId = find_zone_object_id_at_position(M2C_FIELD(object, f32 *, 0), M2C_FIELD(object, f32 *, 4), M2C_FIELD(object, s32 *, 8));
    if (zoneObjectId >= 0) {
        move_node_to_team_list(entry, zoneObjectId);
    }
}

