typedef struct { s16 type; s16 id; f32 box[6]; } LevelObjectEntry;
typedef struct { u8 pad0[0xC]; LevelObjectEntry *entries; u8 pad10[0x12]; s16 count; } LevelObjectList;
void set_active_model(s32, s32, s32);
s32 point_inside_box(f32, f32, f32, f32 *);
s32 test_box_against_frustum_planes(f32 *, s32);
extern LevelObjectList *gCurrentLevel;
extern s32 gObjectList;
extern s32 gActiveModelId;
extern f32 *gView;
extern f32 gLevelOrigin[3];
extern s32 gActiveObjectIds[];

/**
 * Rebuilds gActiveObjectIds (terminated by -1): the ids of all
 * type-5 level entries that are active this frame, i.e. whose box
 * contains the camera position (gView) or, after shifting the box by
 * the level origin, passes the frustum-plane test. Duplicates are
 * skipped. Resets the active model first.
 */
void refresh_active_object_id_list(void) {
    s32 activeCount;
    s32 entryIndex = activeCount = 0, k, alreadyInList;
    LevelObjectEntry *entry;
    f32 shiftedBox[6];

    set_active_model(gObjectList, gActiveModelId, activeCount);
    entryIndex = activeCount;
    entry = gCurrentLevel->entries;
    while (entryIndex < gCurrentLevel->count) {
        if (entry->type == 5) {
            if (point_inside_box(gView[0], gView[1], gView[2], entry->box) != 0) {
                alreadyInList = 0;
                for (k = 0; k < activeCount; k++) {
                    if (gActiveObjectIds[k] == entry->id) {
                        alreadyInList = 1;
                    }
                }
                if (!alreadyInList) {
                    gActiveObjectIds[activeCount++] = entry->id;
                }
            } else {
                shiftedBox[0] = entry->box[0] - gLevelOrigin[0];
                shiftedBox[1] = entry->box[1] - gLevelOrigin[0];
                shiftedBox[2] = entry->box[2] - gLevelOrigin[1];
                shiftedBox[3] = entry->box[3] - gLevelOrigin[1];
                shiftedBox[4] = entry->box[4] - gLevelOrigin[2];
                shiftedBox[5] = entry->box[5] - gLevelOrigin[2];
                if (test_box_against_frustum_planes(shiftedBox, 0xF) != -1) {
                    alreadyInList = 0;
                    for (k = 0; k < activeCount; k++) {
                        if (gActiveObjectIds[k] == entry->id) {
                            alreadyInList = 1;
                        }
                    }
                    if (!alreadyInList) {
                        gActiveObjectIds[activeCount++] = entry->id;
                    }
                }
            }
        }
        entry++;
        entryIndex++;
    }
    gActiveObjectIds[activeCount] = -1;
}
