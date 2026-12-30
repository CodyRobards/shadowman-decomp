typedef struct {
    u8 pad_00[0x58];
    f32 unk_58;
    u8 pad_5C[8];
    f32 unk_64;
    u8 pad_68[0x14];
    f32 unk_7C;
    u8 pad_80[0x20];
} S_401D0;
typedef struct { u8 pad_00[0x3E]; u8 unk_3E; } T_401D0;
typedef struct { u8 pad_00[0x64]; T_401D0 *unk_64; u8 pad_68[4]; s32 unk_6C; } R_401D0;
void init_trace_sweep(s32, s32, f32, S_401D0 *);
void sweep_level_bsp(s32);
void sweep_flagged_objects(void);
void init_level_relative_sweep(s32, s32, f32, S_401D0 *);
void offset_sweep_by_object_position(S_401D0 *);
extern R_401D0 *gActiveObject;
extern s32 gCurrentLevel;
extern T_401D0 *gActiveModel;
extern S_401D0 gSweepState;
extern S_401D0 D_8006A5C0;
extern s32 gTraceResult;
extern s32 gTraceMode;
extern s32 D_8006A5B8;
extern f32 D_8006A6DC;

/**
 * Runs the collision sweep selected by gTraceMode (bit 1: level-relative sweep, saved to D_8006A5C0;
 * bit 2: absolute sweep) and returns the nearest obstruction's bestReach, or 0 with no collision
 * model, a degenerate segment, or no hit.
 */
f32 trace_sweep(s32 fromPtr, s32 toPtr, f32 radius) {
    D_8006A5B8++;
    gActiveModel = gActiveObject->unk_64;
    gCurrentLevel = gActiveObject->unk_6C;
    if (gActiveModel == NULL || gActiveModel->unk_3E != 2) {
        gTraceResult = 0;
        return 0.0f;
    }
    if (gTraceMode & 1) {
        init_level_relative_sweep(fromPtr, toPtr, radius, &gSweepState);
        if (gSweepState.unk_58 == 0.0f) {
            return 0.0f;
        }
        sweep_level_bsp(0);
        offset_sweep_by_object_position(&gSweepState);
        D_8006A5C0 = gSweepState;
    }
    if (gTraceMode & 2) {
        init_trace_sweep(fromPtr, toPtr, radius, &gSweepState);
        if (gSweepState.unk_58 == 0.0f) {
            return 0.0f;
        }
        sweep_flagged_objects();
    }
    if ((gTraceMode & 3) == 3) {
        if (D_8006A5C0.unk_7C < D_8006A6DC) {
            gSweepState = D_8006A5C0;
        }
    }
    {
        f32 bestReach = gSweepState.unk_7C;
        f32 reach = gSweepState.unk_64;
        if (bestReach == reach) {
            return 0.0f;
        }
        return bestReach;
    }
}

