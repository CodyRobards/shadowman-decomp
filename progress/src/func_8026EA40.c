typedef struct { s8 a, b, c; } E8026EA40;
typedef struct { s32 unk0; s32 unk4; u8 pad[0x2C]; } T8026EA40;
typedef struct { u8 pad0[0x18]; s32 unk18; f32 unk1C; u8 pad20[4]; f32 x, y, z; u8 pad30[0x41]; u8 unk71; } O8026EA40;
typedef struct { u8 pad0[0x24]; f32 x, y, z, w; } P8026EA40;
typedef union { s32 w; u8 b[4]; } U8026EA40;
extern E8026EA40 D_800311A0[];
extern s32 gLevelId;
extern s32 gNextLevelId;
extern s8 gAreaId;
extern s8 D_80075F20[];
extern s32 gOverlayEffectAngle;
extern s32 gObjectList;
extern T8026EA40 gLevels[];
extern O8026EA40 gCamera;
extern U8026EA40 gSoundGroupIndex;
extern P8026EA40 *gCurrentLevel;
extern s32 gActiveModelId;
extern u8 gCameraMotion[];
extern s32 gCameraSnapFrames;
s32 func_8026E9E0(void);
void call_effect_channel_handler(s32, s32);
void start_screen_fade(s32, s32, s32, s32, s32);
void func_80275FB8(void);
void func_8025C2B0(void);
void waitPiDmaDone(void);
void func_80107D8C(s32, s32, s32, s32);
void set_active_model(s32, s32, s32);
void func_802D2B40(s32);
void start_motion(void *, void *, s32, s32, s32, s32);
void func_802600D8(s32);
void func_8025C8FC(void);
void func_80251E40(void);
void func_80250DC4(void);

void func_8026EA40(void) {
    if (D_800311A0[gLevelId].b == 1) {
        if (func_8026E9E0() != 0) {
            call_effect_channel_handler(1, 0x1388);
            gNextLevelId = 4;
            gAreaId = 0x13;
            return;
        }
        start_screen_fade(1, 0x1E, 0, 0, 0);
        func_80275FB8();
        if (D_80075F20[1] == -1) {
            func_8025C2B0();
            return;
        }
        waitPiDmaDone();
        func_80107D8C(0x28, -1, 1, 0x7F);
        gOverlayEffectAngle = 1;
        set_active_model(gObjectList, gLevels[gLevelId].unk4, 1);
        {
            s32 value;
            gCamera.unk71 = gSoundGroupIndex.b[3];
            value = *(s32 *)(void *)&gSoundGroupIndex;
            gCamera.x = gCurrentLevel->x;
            gCamera.y = gCurrentLevel->y;
            gCamera.z = gCurrentLevel->z;
            gCamera.unk1C = gCurrentLevel->w;
            gActiveModelId = value;
            gCamera.unk18 = 0;
        }
        func_802D2B40(D_80075F20[1]);
        start_motion(&gCamera, gCameraMotion, 0, 0xA, 0, 2);
        func_802600D8(0);
        func_802600D8(1);
        start_motion(&gCamera, gCameraMotion, -1, 0xA, 0, 0);
        start_motion(&gCamera, gCameraMotion, -1, 0xA, 0, 1);
        call_effect_channel_handler(1, 0x1388);
        gCameraSnapFrames = 4;
    }
    switch (gLevelId) {
    case 10:
        func_8025C8FC();
        func_80251E40();
        func_80250DC4();
        break;
    case 6:
    case 7:
    case 8:
        func_8025C8FC();
        func_80250DC4();
        break;
    }
}

