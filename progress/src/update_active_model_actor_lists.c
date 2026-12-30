extern s32 D_8002D490;
extern s32 gDefaultListHead;
extern s32 *gObjectListHeads;
extern s32 *gTeamListHeads;
extern s32 gSoundGroupIndex;
extern s32 gObjectList;
extern s32 gActiveObjectIds[];
extern s8 gSceneObjectId;
void call_linked_list_callbacks(s32);
void func_80239774(s32);
void refresh_active_object_id_list(void);
s32 set_active_model(s32, s32, s32);

void update_active_model_actor_lists(s32 arg0) {
    s32 prev = gSoundGroupIndex;
    s32 i;

    if (set_active_model(gObjectList, arg0, 0) != 0) {
        call_linked_list_callbacks(gObjectListHeads[arg0]);
        call_linked_list_callbacks(gDefaultListHead);
        call_linked_list_callbacks(gTeamListHeads[arg0]);
        call_linked_list_callbacks(D_8002D490);
        refresh_active_object_id_list();
        for (i = 0; gActiveObjectIds[i] != -1; i++) {
            if (set_active_model(gObjectList, gActiveObjectIds[i], 0) != 0) {
                call_linked_list_callbacks(gObjectListHeads[gActiveObjectIds[i]]);
                call_linked_list_callbacks(gTeamListHeads[gActiveObjectIds[i]]);
            } else {
                func_80239774(gObjectListHeads[gActiveObjectIds[i]]);
                func_80239774(gTeamListHeads[gActiveObjectIds[i]]);
            }
        }
        if (set_active_model(gObjectList, prev, 0) == 0) {
            set_active_model(gObjectList, gSceneObjectId, 0);
        }
    }
}

