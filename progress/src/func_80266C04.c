s32 refresh_active_object_id_list(void);
s32 invoke_callback_on_flagged_objects(s32, s32, s32);
extern s32 gActiveModelId;
extern s32 *gDefaultListHead;
extern s32 **gObjectListHeads;
extern s32 **gTeamListHeads;
extern s32 gActiveObjectIds[];

void func_80266C04(s32 arg0, s32 arg1) {
    s32 i;

    refresh_active_object_id_list();
    if (arg0 & 1) {
        invoke_callback_on_flagged_objects(*gTeamListHeads[gActiveModelId], arg0, arg1);
        for (i = 0; gActiveObjectIds[i] != -1; i++) {
            invoke_callback_on_flagged_objects(*gTeamListHeads[gActiveObjectIds[i]], arg0, arg1);
        }
    }
    arg0 &= ~1;
    if (arg0 != 0) {
        invoke_callback_on_flagged_objects(*gObjectListHeads[gActiveModelId], arg0, arg1);
        for (i = 0; gActiveObjectIds[i] != -1; i++) {
            invoke_callback_on_flagged_objects(*gObjectListHeads[gActiveObjectIds[i]], arg0, arg1);
        }
        invoke_callback_on_flagged_objects(*gDefaultListHead, arg0, arg1);
    }
}

