s32 set_active_model(s32, s32, s32);
extern s32 gActiveModelId;
extern s32 gObjectList;
extern s8 gSceneObjectId;

void restore_previous_active_model(s16 arg0) {
    if ((set_active_model(gObjectList, arg0, 0) == 0) && (gSceneObjectId != -1) && (set_active_model(gObjectList, gSceneObjectId, 0) == 0)) {
        set_active_model(gObjectList, gActiveModelId, 0);
    }
}

