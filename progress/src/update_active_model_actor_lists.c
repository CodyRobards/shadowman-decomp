extern s32 D_8002D490;
extern s32 D_8002E0A0;
extern s32 *gObjectListHeads;
extern s32 *gTeamListHeads;
extern s32 gSoundGroupIndex;
extern s32 gObjectList;
extern s32 D_80074CF8[];
extern s8 gSceneObjectId;
void call_linked_list_callbacks(s32);
void func_80239774(s32);
void func_80260F00(void);
s32 set_active_model(s32, s32, s32);

void update_active_model_actor_lists(s32 arg0) {
    s32 prev = gSoundGroupIndex;
    s32 i;

    if (set_active_model(gObjectList, arg0, 0) != 0) {
        call_linked_list_callbacks(gObjectListHeads[arg0]);
        call_linked_list_callbacks(D_8002E0A0);
        call_linked_list_callbacks(gTeamListHeads[arg0]);
        call_linked_list_callbacks(D_8002D490);
        func_80260F00();
        for (i = 0; D_80074CF8[i] != -1; i++) {
            if (set_active_model(gObjectList, D_80074CF8[i], 0) != 0) {
                call_linked_list_callbacks(gObjectListHeads[D_80074CF8[i]]);
                call_linked_list_callbacks(gTeamListHeads[D_80074CF8[i]]);
            } else {
                func_80239774(gObjectListHeads[D_80074CF8[i]]);
                func_80239774(gTeamListHeads[D_80074CF8[i]]);
            }
        }
        if (set_active_model(gObjectList, prev, 0) == 0) {
            set_active_model(gObjectList, gSceneObjectId, 0);
        }
    }
}

