/* One entry of gLevelFlagIdTable: the story flag id associated with a
 * level id. The table is searched linearly until an entry with a negative
 * levelId terminates it. */
typedef struct {
    s32 levelId;
    s32 flagId;
} LevelFlagEntry;
extern LevelFlagEntry gLevelFlagIdTable[];

/**
 * Returns the story flag id for the given level id by searching
 * gLevelFlagIdTable for a matching levelId. Callers pass gLevelId and feed
 * the result to flag_is_set/set_flag. If no entry matches, the terminating
 * entry's flagId is returned.
 */
s32 get_level_flag_id(s32 levelId) {
    s32 i;

    for (i = 0; gLevelFlagIdTable[i].levelId >= 0; i++) {
        if (levelId == gLevelFlagIdTable[i].levelId) break;
    }
    return gLevelFlagIdTable[i].flagId;
}
