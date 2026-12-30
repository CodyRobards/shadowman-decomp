extern s32 D_80075F50;
extern u8 gEntryTotals[];
extern s32 gCameraViewIndex;
extern s16 gCameraViewTable[][3];
extern u8 gTextureArchive[];
extern s32 gLevelId;
extern u8 gCameraAuxBuffer[];
extern s32 gTransitionMesh[];
extern u8 gLevels[];
s32 load_texture_bank();
s32 load_model_from_archive();
s32 update_camera_texture();
s32 scale_model_row_range(f32);
s32 scale_model_rows(s32, f32);
typedef struct { u8 p[8]; s16 m8; u8 q[0x2a]; } Row;
/**
 * Picks the camera view variant from the flag bits in D_80075F50 (falling back to the current level's
 * kind), loads that variant's model and aux data from the level archive into the preallocated camera
 * buffers, and sets the camera texture it selects. Variant 0 instead refreshes the texture from the
 * camera event flags. Two other bits in the same flag word optionally scale the loaded model's rows by
 * 0.5 or scale the row range selected by the camera-motion joint.
 */
void load_camera_model(void) {
    s32 *modelSlot;
    s32 *cameraWords;
    u8 *entryState;
    Row *levels;
    if (D_80075F50 & 0x20) {
        gCameraViewIndex = 2;
    } else if (D_80075F50 & 0x40) {
        gCameraViewIndex = 3;
    } else if (D_80075F50 & 0x80) {
        gCameraViewIndex = 5;
    } else if (D_80075F50 & 0x100) {
        gCameraViewIndex = 4;
    } else if (D_80075F50 & 0x200) {
        gCameraViewIndex = 6;
    } else if ((levels = (Row *)gLevels, levels[gLevelId].m8) == 0) {
        gCameraViewIndex = 1;
    } else {
        gCameraViewIndex = 0;
    }
    modelSlot = gTransitionMesh;
    load_model_from_archive(gTextureArchive, gCameraViewTable[gCameraViewIndex][0], gCameraViewTable[gCameraViewIndex][1], modelSlot, gCameraAuxBuffer, 4);
    if (gCameraViewIndex != 0) {
        cameraWords = modelSlot - 0x19;
        cameraWords[0x20] = load_texture_bank(gCameraViewTable[gCameraViewIndex][2], cameraWords[0x20], 0);
    } else {
        update_camera_texture(1);
    }
    entryState = gEntryTotals;
    if (*(s32 *)(entryState + 0x30) & 4) {
        scale_model_rows(gTransitionMesh[0], 0.5f);
    }
    if (*(s32 *)(gEntryTotals + 0x30) & 0x400) {
        scale_model_row_range(*(f32 *)0x2181D4);
    }
}
