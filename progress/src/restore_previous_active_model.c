s32 set_active_model(s32, s32, s32);
extern s32 gActiveModelId;
extern s32 gObjectList;
extern s8 gSceneObjectId;

/**
 * Restores the active model after an actor update/draw disturbed it: tries to reactivate the saved
 * object's already-loaded model (set_active_model mode 0); if that fails and a scene object is set
 * (gSceneObjectId != -1), tries the scene object's model; if that also fails, falls back to
 * gActiveModelId. Called by the actor update at both its early-out and normal exits with the
 * gSoundGroupIndex saved on entry.
 */
void restore_previous_active_model(s16 savedObjectId) {
    if ((set_active_model(gObjectList, savedObjectId, 0) == 0) && (gSceneObjectId != -1) && (set_active_model(gObjectList, gSceneObjectId, 0) == 0)) {
        set_active_model(gObjectList, gActiveModelId, 0);
    }
}

