extern s32 flag_is_set(s32);
extern s8 gLevelStartInfo[];
extern s32 gLevelId;

/**
 * Returns true when the current level is 0, that level's start record has its second byte set to 1,
 * and flag 10 is set. Callers use this to take the alternate level-entry path/effect instead of the
 * normal one.
 */
s32 is_level_zero_alternate_route_enabled(void) {
    if (gLevelStartInfo[gLevelId * 3 + 1] == 1 && gLevelId == 0 && flag_is_set(0xA) != 0) {
        return 1;
    }
    return 0;
}

