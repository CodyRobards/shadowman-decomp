/* One gLevels record (0x34 bytes); only the s16 at +8 is read here. */
typedef struct {
    u8 pad00[8];
    s16 field08;
    u8 pad0A[0x34 - 0x0A];
} LevelRecord;
extern LevelRecord gLevels[];
extern s32 gLevelId;

/**
 * Return id, or id + 1 when the current level record says so.
 *
 * If the s16 at +8 of gLevels[gLevelId] is zero the id is returned
 * unchanged; otherwise id + 1 is returned. One of the small id-adjustment
 * helpers in this segment (next to get_camera_contact_sound_id), reached
 * through a table rather than called directly.
 */
s16 maybe_increment_id_for_current_level(s16 id) {
    if (gLevels[gLevelId].field08 == 0) {
        return id;
    }
    return (s16)(id + 1);
}
