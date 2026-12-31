/* One menu transition selection: target level and area/entry in it. */
typedef struct { s32 levelId; s32 areaId; } T;
extern s32 gPendingTransitionIndex;
extern T gLevelTransitionTable[];
extern struct { u8 v; } gAreaId;
#define gAreaId gAreaId.v
extern s32 gLevelId;
extern s32 gNextLevelId;
extern void noop_level_transition_hook(s32);
extern void reset_level_entry_flags(void);
extern void swap_spawned_object_values_by_area(void);
extern void wait_for_pending_model_loads(void);
extern void reset_all_model_entries(void);
extern void start_level_entry(s32);

/**
 * Processes the pending level transition selected in the menu (the caller
 * passes gPendingTransitionIndex, -1 when nothing is pending). The entry
 * for the current area is recorded; if it stays in the current level, the
 * aim/model reset calls run (plus a level-10 setup) and the level entry
 * starts, otherwise the target level is queued in gNextLevelId. The
 * pending index is cleared either way.
 */
void process_pending_level_transition(s32 pendingIndex)
{
    T *entry;
    T *table;

    noop_level_transition_hook(pendingIndex);
    if (gPendingTransitionIndex != -1) {
        table = gLevelTransitionTable;
        entry = table + pendingIndex;
        gAreaId = entry->areaId;
        if (entry->levelId == gLevelId) {
            reset_level_entry_flags();
            if (gLevelId == 10) {
                swap_spawned_object_values_by_area();
            }
            wait_for_pending_model_loads();
            reset_all_model_entries();
            gPendingTransitionIndex = -1;
            start_level_entry(entry->areaId);
        } else {
            gNextLevelId = entry->levelId;
            gPendingTransitionIndex = -1;
        }
    }
}
