typedef struct { char pad0[0x64]; void *m64; char pad68[0x4]; s32 m6C; char pad70[0x10]; s32 m80; } Arg0;
typedef struct { char pad0[0x3E]; u8 m3E; } TA0;
typedef struct { s32 a; s32 b; s32 c; } Words3;
typedef struct { char pad0[0x1C]; s32 m1C; } Rec3;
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
void func_80237708(void);
void emit_entity_pool_lights(void);
void update_emitter_lights(void);

void collect_and_emit_active_object(void *arg0) {
    void *temp_a0;
    if (gSystemFlags & 8) {
        gActiveObject = arg0;
        temp_a0 = ((Arg0 *) arg0)->m64;
        gCurrentLevel = ((Arg0 *) arg0)->m6C;
        gActiveModel = temp_a0;
        gLoadedObject = ((Arg0 *) arg0)->m80;
        if (((TA0 *) temp_a0)->m3E == 2) {
            update_emitter_lights();
            emit_entity_pool_lights();
            *(Words3 *)gViewPosition = *(Words3 *)((s8 *)gView + 0x30);
            gModelPlanes = ((Rec3 *) gActiveModel)->m1C;
            prepare_view_culling_state();
            gVisibleRegionBoundsCount = 0;
            *(Words3 *)gCameraPositionCopy = *(Words3 *)gLevelOrigin;
            traverse_bsp_collect_faces(0, 0xF);
            emit_active_model_display_lists();
            func_80237708();
        }
    }
}
