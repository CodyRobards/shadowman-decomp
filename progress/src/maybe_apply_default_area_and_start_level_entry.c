s32 check_and_start_level_entry(void);
extern u8 gLevelStartInfo[];
extern s32 gLevelId;
extern u8 gAreaId;
extern u8 gEffectState[];

void maybe_apply_default_area_and_start_level_entry(void) {
    u8 *p = gEffectState;
    if (p[0x8C] == 3) {
        gAreaId = gLevelStartInfo[gLevelId * 3 + 2];
        p[0x8C] = 2;
    }
    if (p[6] == 0) {
        check_and_start_level_entry();
    }
}

