typedef struct {
    u8 pad00[3];
    u8 shadeSaved;
    s32 colorWord;
} RestoredVertexShade;
typedef struct { RestoredVertexShade *vertex; s32 color; } SavedShadeEntry;
extern SavedShadeEntry gSavedShades[];
extern u32 gSavedShadeCount;

/**
 * Undoes the light passes' vertex shading: for each entry saved by
 * apply_light_to_vertices / accumulate_light_shades / apply_spot_light,
 * clears the vertex's shadeSaved flag (byte +3) and writes its original
 * pre-light colour word back. Called by collect_and_emit_active_object
 * after the display lists have been emitted.
 */
void restore_saved_shades(void) {
    SavedShadeEntry *saved = gSavedShades;
    u32 i;
    for (i = 0; i < gSavedShadeCount; i++) {
        saved->vertex->shadeSaved = 0;
        saved->vertex->colorWord = saved->color;
        saved++;
    }
}
