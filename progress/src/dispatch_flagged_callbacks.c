void invoke_callback_on_flagged_objects(s32 a, s32 b, s32 c);
extern s32 gActiveModelId;
extern s32 **gObjectListHeads;
extern s32 **gTeamListHeads;

/**
 * Dispatches a callback over linked objects whose flag word matches the given flags: bit 0 also visits
 * the current model's team list, and any remaining flag bits visit the current model's object list.
 */
void dispatch_flagged_callbacks(s32 flags, s32 callback) {
    if (flags & 1) {
        invoke_callback_on_flagged_objects(*gTeamListHeads[gActiveModelId], flags, callback);
    }
    flags &= ~1;
    if (flags != 0) {
        invoke_callback_on_flagged_objects(*gObjectListHeads[gActiveModelId], flags, callback);
    }
}

