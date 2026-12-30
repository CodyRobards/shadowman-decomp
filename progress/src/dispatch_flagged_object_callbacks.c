s32 refresh_active_object_id_list(void);
s32 invoke_callback_on_flagged_objects(s32, s32, s32);
extern s32 gActiveModelId;
extern s32 *gDefaultListHead;
extern s32 **gObjectListHeads;
extern s32 **gTeamListHeads;
extern s32 gActiveObjectIds[];

/**
 * Refreshes the active object id list, then dispatches the flagged-object
 * callback (with the given flags and callback argument) over the object lists:
 * if flag bit 0 is set, over the team lists of the active model and each active
 * object; then with bit 0 cleared, if any flags remain, over the object lists
 * of the active model and each active object plus the default list.
 */
void dispatch_flagged_object_callbacks(s32 flags, s32 callbackArg) {
    s32 i;

    refresh_active_object_id_list();
    if (flags & 1) {
        invoke_callback_on_flagged_objects(*gTeamListHeads[gActiveModelId], flags, callbackArg);
        for (i = 0; gActiveObjectIds[i] != -1; i++) {
            invoke_callback_on_flagged_objects(*gTeamListHeads[gActiveObjectIds[i]], flags, callbackArg);
        }
    }
    flags &= ~1;
    if (flags != 0) {
        invoke_callback_on_flagged_objects(*gObjectListHeads[gActiveModelId], flags, callbackArg);
        for (i = 0; gActiveObjectIds[i] != -1; i++) {
            invoke_callback_on_flagged_objects(*gObjectListHeads[gActiveObjectIds[i]], flags, callbackArg);
        }
        invoke_callback_on_flagged_objects(*gDefaultListHead, flags, callbackArg);
    }
}
