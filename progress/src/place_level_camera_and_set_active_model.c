typedef struct { s32 x, y, z; } V3_8025C8FC;
typedef struct { u8 pad0[0x24]; V3_8025C8FC unk24; u8 pad30[0x41]; u8 unk71; } S_80075568_t;
extern S_80075568_t gCamera;
extern V3_8025C8FC gLevelCameraPresetPositions[];
extern u8 gLevelCameraPresetBytes[];
extern s32 gActiveModelId;
extern s32 gObjectList;
extern s32 gLevelId;
extern s8 gSceneObjectId;
extern s8 gAreaId;
s32 set_active_model();

/**
 * Level-start camera/model fixup for levels 6, 7, 8 and 10: in area 1 it copies that level's preset
 * camera position (gLevelCameraPresetPositions) and preset byte (gLevelCameraPresetBytes, into
 * gCamera+0x71) from the preset tables filled at load time. It then records the scene object id as the
 * active model and calls set_active_model(gObjectList, gSceneObjectId, 1). Called by setup_level_scene
 * and start_level_and_place_camera.
 */
void place_level_camera_and_set_active_model(void) {
    switch (gLevelId) {
    case 6:
        if (gAreaId == 1) {
            gCamera.unk24 = gLevelCameraPresetPositions[0];
            gCamera.unk71 = gLevelCameraPresetBytes[0];
        }
        break;
    case 7:
        if (gAreaId == 1) {
            gCamera.unk24 = gLevelCameraPresetPositions[1];
            gCamera.unk71 = gLevelCameraPresetBytes[1];
        }
        break;
    case 8:
        if (gAreaId == 1) {
            gCamera.unk24 = gLevelCameraPresetPositions[2];
            gCamera.unk71 = gLevelCameraPresetBytes[2];
        }
        break;
    case 10:
        if (gAreaId == 1) {
            gCamera.unk24 = gLevelCameraPresetPositions[3];
            gCamera.unk71 = gLevelCameraPresetBytes[3];
        }
        break;
    }
    gActiveModelId = gSceneObjectId;
    set_active_model(gObjectList, gSceneObjectId, 1);
}

