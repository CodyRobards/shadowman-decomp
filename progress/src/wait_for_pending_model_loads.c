/* A loaded model; only its state byte matters here. State 3 is
 * "still loading" (see set_active_model): the background thread
 * fills the model in asynchronously. */
typedef struct { u8 pad[0x3E]; u8 state; } Model802D1834;
/* One slot of the model-entry table (stride 0x28). */
typedef struct { u8 pad[0x20]; Model802D1834 *model; u8 pad2[4]; } ModelEntry802D1834;
extern void pump_background_thread(void);
extern u32 gHighestModelEntryIndex;
extern ModelEntry802D1834 *gModelEntries;

/**
 * Waits until no model is still loading. For each entry up to
 * gHighestModelEntryIndex whose model is in state 3 (loading), spin
 * on pump_background_thread() (which runs the background loader
 * thread) until the model leaves state 3. Called before a new model
 * is loaded (set_active_model mode 1) and while a same-level entry
 * is being set up in process_pending_level_transition.
 */
void wait_for_pending_model_loads(void) {
    u32 index;
    for (index = 0; gHighestModelEntryIndex >= index; index++) {
        Model802D1834 *model = gModelEntries[index].model;
        if (model == NULL || model->state != 3) continue;
        while (gModelEntries[index].model->state == 3) {
            pump_background_thread();
        }
    }
}
