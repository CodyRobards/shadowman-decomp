typedef struct { f32 minX, maxX, minY, maxY, minZ, maxZ; } AxisAlignedBox;
typedef struct { s16 type; s16 pad; AxisAlignedBox box; } LevelTriggerRecord;
typedef struct { u8 pad0[0xC]; LevelTriggerRecord *records; u8 pad10[0x12]; s16 recordCount; } LevelTriggerHeader;
typedef struct WaterBoxNode { struct WaterBoxNode *next; s32 unk4; AxisAlignedBox *box; } WaterBoxNode;
typedef struct { u8 pad0[0x24]; f32 x, y, z; } CameraPosition;
s32 point_inside_box(f32, f32, f32, void *);
s32 point_inside_expanded_box(f32, f32, f32, void *, f32);
extern WaterBoxNode *gCollisionBoxListHead;
extern f32 gWaterLevel;
extern s32 gWaterFxActive;
extern LevelTriggerHeader *gCurrentLevel;
extern s32 gCameraInWater;
extern CameraPosition gCamera;

/**
 * Updates whether the camera is underwater: clears the in-water and water-FX
 * flags, then scans the current level's trigger records (type 2 = water,
 * type 6 = water with surface effects), testing the camera position (raised
 * by a ROM offset) against each record's box expanded by a ROM radius, and
 * tracks the highest water surface found. Finally it walks the gCollisionBoxListHead
 * water-box list, marking the camera in water (with effects) if it is inside
 * any listed box.
 */
void update_camera_underwater_state(void) {
    s32 recordIndex;
    s32 recordCount;
    LevelTriggerRecord *record;
    WaterBoxNode *waterNode;

    gCameraInWater = 0;
    gWaterFxActive = 0;
    recordCount = gCurrentLevel->recordCount;
    record = gCurrentLevel->records;
    recordIndex = 0;
    if (recordCount > 0) {
        f32 cameraYOffset = *(f32 *)0x218168;
        f32 boxExpandRadius = *(f32 *)0x21816C;
        do {
            switch (record->type) {
            case 2:
                if (point_inside_expanded_box(gCamera.x, gCamera.y - cameraYOffset, gCamera.z, &record->box, boxExpandRadius)) {
                    if (gCameraInWater == 0) {
                        gWaterLevel = record->box.maxY;
                        gCameraInWater = 1;
                    } else if (record->box.maxY > gWaterLevel) {
                        gWaterLevel = record->box.maxY;
                    }
                }
                break;
            case 6:
                if (point_inside_expanded_box(gCamera.x, gCamera.y - cameraYOffset, gCamera.z, &record->box, boxExpandRadius)) {
                    if (gCameraInWater == 0) {
                        gCameraInWater = 1;
                        gWaterLevel = record->box.maxY;
                    } else if (record->box.maxY > gWaterLevel) {
                        gWaterLevel = record->box.maxY;
                    }
                    gWaterFxActive = 1;
                }
                break;
            }
            record++;
            do { recordIndex++; } while (0);
        } while (recordIndex < recordCount);
    }
    waterNode = gCollisionBoxListHead;
    if (waterNode != NULL) {
        CameraPosition *cameraPos = &gCamera;
        f32 nodeYOffset = *(f32 *)0x218170;
        do {
            AxisAlignedBox *nodeBox = waterNode->box;
            if (nodeBox != NULL && point_inside_box(cameraPos->x, cameraPos->y - nodeYOffset, cameraPos->z, nodeBox)) {
                gWaterLevel = nodeBox->maxY;
                gCameraInWater = 1;
                gWaterFxActive = 1;
            }
            waterNode = waterNode->next;
        } while (waterNode != NULL);
    }
}
