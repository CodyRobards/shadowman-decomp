typedef struct {
    char pad[0x3E];
    u8 modelType;
} Obj418;

typedef struct {
    char pad[0x64];
    Obj418 *model;
    s32 pad68;
    s32 level;
} Src418;

typedef struct {
    char pad[0x58];
    f32 length;
    char pad5C[0x1C];
    s32 hit;
} State418;

extern Src418 *gActiveObject;
extern s32 gCurrentLevel;
extern Obj418 *gActiveModel;
extern State418 gSweepState;
extern s32 gTraceResult;
extern s32 gTraceAnyHitOnly;
extern s32 gTraceMode;
void init_trace_sweep(s32, s32, f32, State418 *);
void sweep_level_bsp(s32);
void sweep_flagged_objects(void);
void init_level_relative_sweep(s32, s32, f32, State418 *);
void offset_sweep_by_object_position(State418 *);

/**
 * Traces a sphere sweep from `from` to `to` with the given radius and returns
 * the trace result (0 when the active object's model is missing, is not type
 * 2, or the sweep has zero length). Mode bit 1 runs a level-relative sweep
 * against the level BSP (offset into world space afterwards, falling back to
 * the flagged-object sweep when nothing was hit and mode bit 2 is also set);
 * mode bit 2 alone runs the flagged-object sweep directly.
 */
s32 trace_line_of_sight(s32 from, s32 to, f32 radius, s32 modeFlags) {
    State418 *state = &gSweepState;
    Obj418 *obj;
    s32 tmp;

    obj = gActiveObject->model;
    tmp = gActiveObject->level;
    state->hit = 0;
    gActiveModel = obj;
    gCurrentLevel = tmp;
    if (obj == 0) {
        goto fail;
    }
    if (obj->modelType != 2) {
        return 0;
    }
    if (modeFlags & 1) {
        gTraceMode = 1;
        init_level_relative_sweep(from, to, radius, state);
        if (state->length == 0.0f) {
            return 0;
        }
        gTraceAnyHitOnly = 1;
        sweep_level_bsp(0);
        offset_sweep_by_object_position(state);
        if (state->hit != 1 && (modeFlags & 2)) {
            gTraceMode = 2;
            init_trace_sweep(from, to, radius, state);
            gTraceAnyHitOnly = 1;
            sweep_flagged_objects();
        }
    } else if (modeFlags & 2) {
        init_trace_sweep(from, to, radius, state);
        if (state->length == 0.0f) {
fail:
            return 0;
        }
        gTraceAnyHitOnly = 1;
        sweep_flagged_objects();
    }
    return gTraceResult;
}
