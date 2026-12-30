typedef struct { char pad[0xC]; char *list; char pad2[0x12]; s16 count; } Hdr_802734B0;
extern Hdr_802734B0 *gCurrentLevel;
extern s32 gActiveModelId;
extern s32 gObjectList;
s32 set_active_model(s32, s8, s32);
s32 point_inside_box(f32, f32, s32, void *);

/**
 * Tests whether a point belongs to the active model: if the model id byte at point+0x71 is already the
 * active model it returns 1; otherwise it activates that model and scans the current level's box list
 * (stride 0x1C) for a type-5 box containing the point (point_inside_box on the point's x/y/z) whose
 * model id matches the active model, returning 1 on a hit and 0 otherwise.
 */
s32 check_point_in_active_model_box(f32 *point) {
    char *boxEntry;
    s32 entryIndex;
    s8 modelId;

    modelId = ((s8 *)point)[0x71];
    if (modelId == gActiveModelId) return 1;
    if (set_active_model(gObjectList, modelId, 2) != 0) {
        boxEntry = gCurrentLevel->list;
        for (entryIndex = 0; entryIndex < gCurrentLevel->count; entryIndex++) {
            if (*(s16 *)boxEntry == 5 && point_inside_box(point[0], point[1], ((s32 *)point)[2], boxEntry + 4) != 0) {
                if (*(s16 *)(boxEntry + 2) == gActiveModelId) return 1;
            }
            boxEntry += 0x1C;
        }
    }
    return 0;
}

