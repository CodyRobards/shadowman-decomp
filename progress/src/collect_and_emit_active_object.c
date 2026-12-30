typedef struct { char pad0[0x64]; void *model; char pad68[0x4]; s32 level; char pad70[0x10]; s32 loadedObject; } ActiveObjectFields;
typedef struct { char pad0[0x3E]; u8 kind; } ActiveModelKind;
typedef struct { s32 x; s32 y; s32 z; } Vec3Words;
typedef struct { char pad0[0x1C]; s32 planes; } ActiveModelPlanes;
extern s32 gSystemFlags;
extern s32 gLoadedObject;
extern s16 gVisibleRegionBoundsCount;
extern s32 gViewPosition[];
extern s32 gModelPlanes;
extern void *gActiveObject;
extern s32 gCurrentLevel;
extern void *gView;
extern s32 gCameraPositionCopy[];
extern s32 gLevelOrigin[];
extern void *gActiveModel;
void prepare_view_culling_state(void);
void emit_active_model_display_lists(void);
void traverse_bsp_collect_faces(s32, s32);
void restore_saved_shades(void);
void emit_entity_pool_lights(void);
void update_emitter_lights(void);

/**
 * Publishes the active object (found by id in update_frame_phase2) as the
 * current object/model/level, and if system flag 8 is set and its model
 * is kind 2, refreshes the emitter/entity-pool lights, copies the view
 * position and model planes, resets the visible-region bounds count,
 * collects BSP faces for the view, emits the model's display lists, and
 * restores the saved vertex shades baked by the light pass.
 */
void collect_and_emit_active_object(void *object) {
    void *model;
    if (gSystemFlags & 8) {
        gActiveObject = object;
        model = ((ActiveObjectFields *) object)->model;
        gCurrentLevel = ((ActiveObjectFields *) object)->level;
        gActiveModel = model;
        gLoadedObject = ((ActiveObjectFields *) object)->loadedObject;
        if (((ActiveModelKind *) model)->kind == 2) {
            update_emitter_lights();
            emit_entity_pool_lights();
            *(Vec3Words *)gViewPosition = *(Vec3Words *)((s8 *)gView + 0x30);
            gModelPlanes = ((ActiveModelPlanes *) gActiveModel)->planes;
            prepare_view_culling_state();
            gVisibleRegionBoundsCount = 0;
            *(Vec3Words *)gCameraPositionCopy = *(Vec3Words *)gLevelOrigin;
            traverse_bsp_collect_faces(0, 0xF);
            emit_active_model_display_lists();
            restore_saved_shades();
        }
    }
}
