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
void func_8024059C(s32, s32, f32, S_401D0 *);
void func_80240A80(s32);
void func_802412CC(void);
void func_80241838(s32, s32, f32, S_401D0 *);
void func_80241A24(S_401D0 *);
extern R_401D0 *gActiveObject;
extern s32 gCurrentLevel;
extern T_401D0 *gActiveModel;
extern S_401D0 gSweepState;
extern S_401D0 D_8006A5C0;
extern s32 gTraceResult;
extern s32 gTraceMode;
extern s32 D_8006A5B8;
extern f32 D_8006A6DC;

f32 func_802401D0(s32 arg0, s32 arg1, f32 arg2) {
    D_8006A5B8++;
    gActiveModel = gActiveObject->unk_64;
    gCurrentLevel = gActiveObject->unk_6C;
    if (gActiveModel == NULL || gActiveModel->unk_3E != 2) {
        gTraceResult = 0;
        return 0.0f;
    }
    if (gTraceMode & 1) {
        func_80241838(arg0, arg1, arg2, &gSweepState);
        if (gSweepState.unk_58 == 0.0f) {
            return 0.0f;
        }
        func_80240A80(0);
        func_80241A24(&gSweepState);
        D_8006A5C0 = gSweepState;
    }
    if (gTraceMode & 2) {
        func_8024059C(arg0, arg1, arg2, &gSweepState);
        if (gSweepState.unk_58 == 0.0f) {
            return 0.0f;
        }
        func_802412CC();
    }
    if ((gTraceMode & 3) == 3) {
        if (D_8006A5C0.unk_7C < D_8006A6DC) {
            gSweepState = D_8006A5C0;
        }
    }
    {
        f32 a = gSweepState.unk_7C;
        f32 b = gSweepState.unk_64;
        if (a == b) {
            return 0.0f;
        }
        return a;
    }
}

