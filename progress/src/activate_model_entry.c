typedef struct { char pad[0x3E]; u8 state; } ModelLoadState;
typedef struct { char pad[0x20]; ModelLoadState *model; char pad2[0x4]; } ModelEntry;
extern ModelEntry *gModelEntries;
extern char D_2D0FFC[]; /* load_model_for_object's entry (0x802D0FFC): queued as the background task */
s32 is_background_task_busy(void);
s32 post_background_task(char *, s32, s32, s32);

/**
 * If model entry entryIndex is idle (model state 0) and no background
 * task is pending, mark the model as loading (state 3) and queue
 * load_model_for_object(entryIndex) on the background thread.
 * Called by process_level_zones_at_point for a type-1 zone that
 * contains the camera point.
 */
void activate_model_entry(s32 entryIndex) {
    if (gModelEntries[entryIndex].model->state == 0 && is_background_task_busy() == 0) {
        gModelEntries[entryIndex].model->state = 3;
        post_background_task(D_2D0FFC, entryIndex, 0, 0);
    }
}
