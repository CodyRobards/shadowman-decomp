typedef struct {
    char pad[0x3E];
    u8 unk3E;
} Obj418;

typedef struct {
    char pad[0x64];
    Obj418 *unk64;
    s32 pad68;
    s32 unk6C;
} Src418;

typedef struct {
    char pad[0x58];
    f32 unk58;
    char pad5C[0x1C];
    s32 unk78;
} State418;

extern Src418 *gActiveObject;
extern s32 gCurrentLevel;
extern Obj418 *gActiveModel;
extern State418 gSweepState;
extern s32 gTraceResult;
extern s32 gTraceAnyHitOnly;
extern s32 gTraceMode;
void init_trace_sweep(s32, s32, f32, State418 *);
void func_80240A80(s32);
void func_802412CC(void);
void init_level_relative_sweep(s32, s32, f32, State418 *);
void func_80241A24(State418 *);

s32 traceLineOfSight(s32 arg0, s32 arg1, f32 arg2, s32 arg3) {
    State418 *state = &gSweepState;
    Obj418 *obj;
    s32 tmp;

    obj = gActiveObject->unk64;
    tmp = gActiveObject->unk6C;
    state->unk78 = 0;
    gActiveModel = obj;
    gCurrentLevel = tmp;
    if (obj == 0) {
        goto fail;
    }
    if (obj->unk3E != 2) {
        return 0;
    }
    if (arg3 & 1) {
        gTraceMode = 1;
        init_level_relative_sweep(arg0, arg1, arg2, state);
        if (state->unk58 == 0.0f) {
            return 0;
        }
        gTraceAnyHitOnly = 1;
        func_80240A80(0);
        func_80241A24(state);
        if (state->unk78 != 1 && (arg3 & 2)) {
            gTraceMode = 2;
            init_trace_sweep(arg0, arg1, arg2, state);
            gTraceAnyHitOnly = 1;
            func_802412CC();
        }
    } else if (arg3 & 2) {
        init_trace_sweep(arg0, arg1, arg2, state);
        if (state->unk58 == 0.0f) {
fail:
            return 0;
        }
        gTraceAnyHitOnly = 1;
        func_802412CC();
    }
    return gTraceResult;
}

