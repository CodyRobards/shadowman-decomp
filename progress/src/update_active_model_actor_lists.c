extern s32 D_8002D490;
extern s32 gDefaultListHead;
extern s32 *gObjectListHeads;
extern s32 *gTeamListHeads;
extern s32 gSoundGroupIndex;
extern s32 gObjectList;
extern s32 gActiveObjectIds[];
extern s8 gSceneObjectId;
void call_linked_list_callbacks(s32);
void call_linked_list_state_1_or_2_callbacks(s32);
void refresh_active_object_id_list(void);
s32 set_active_model(s32, s32, s32);

/**
 * Updates the actor/object lists for the active model: if the active model loads, runs the linked-list
 * callbacks for its object, default and team lists plus the list at D_8002D490, refreshes the active
 * object id list, then for each active object either runs its callbacks (model loaded) or the filtered
 * callbacks (model not loaded), and finally restores the previously active model or falls back to the
 * scene object id.
 */
void update_active_model_actor_lists(s32 activeModelId) {
    s32 savedModelId = gSoundGroupIndex;
    s32 activeIndex;

    if (set_active_model(gObjectList, activeModelId, 0) != 0) {
        call_linked_list_callbacks(gObjectListHeads[activeModelId]);
        call_linked_list_callbacks(gDefaultListHead);
        call_linked_list_callbacks(gTeamListHeads[activeModelId]);
        call_linked_list_callbacks(D_8002D490);
        refresh_active_object_id_list();
        for (activeIndex = 0; gActiveObjectIds[activeIndex] != -1; activeIndex++) {
            if (set_active_model(gObjectList, gActiveObjectIds[activeIndex], 0) != 0) {
                call_linked_list_callbacks(gObjectListHeads[gActiveObjectIds[activeIndex]]);
                call_linked_list_callbacks(gTeamListHeads[gActiveObjectIds[activeIndex]]);
            } else {
                call_linked_list_state_1_or_2_callbacks(gObjectListHeads[gActiveObjectIds[activeIndex]]);
                call_linked_list_state_1_or_2_callbacks(gTeamListHeads[gActiveObjectIds[activeIndex]]);
            }
        }
        if (set_active_model(gObjectList, savedModelId, 0) == 0) {
            set_active_model(gObjectList, gSceneObjectId, 0);
        }
    }
}

