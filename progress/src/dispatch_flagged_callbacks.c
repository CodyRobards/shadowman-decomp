void invoke_callback_on_flagged_objects(s32 a, s32 b, s32 c);
extern s32 gActiveModelId;
extern s32 **gObjectListHeads;
extern s32 **gTeamListHeads;

void dispatch_flagged_callbacks(s32 arg0, s32 arg1) {
    if (arg0 & 1) {
        invoke_callback_on_flagged_objects(*gTeamListHeads[gActiveModelId], arg0, arg1);
    }
    arg0 &= ~1;
    if (arg0 != 0) {
        invoke_callback_on_flagged_objects(*gObjectListHeads[gActiveModelId], arg0, arg1);
    }
}

