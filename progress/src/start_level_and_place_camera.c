typedef struct { f32 x, y, z; } LevelVec3;
typedef struct { u8 pad0[0x18]; f32 vx, vy, vz; LevelVec3 pos; u8 pad30[0x41]; u8 activeModelId; } CameraBody;
typedef struct { u8 pad0[2]; u8 enabled; u8 modelId; s16 x, y, z; u8 padA[2]; f32 vy; } SpawnOverride;
typedef struct { u8 pad0[0x24]; LevelVec3 pos; f32 vy; } LevelSpawnPoint;
typedef struct { u8 pad0[7]; u8 modelId; u8 pad8[0x2C]; } LevelRecord;
void debug_trace_stub(void *);
s32 flag_is_set(s32);
void set_flag(s32);
u8 task_is_active(s32);
void load_level(s32);
void place_level_camera_and_set_active_model(void);
void set_active_model(s32, s8, s32);
extern u8 D_20A0B0[];
extern s8 gEffectState;
extern s32 gLevelId;
extern SpawnOverride gEntryTotals;
extern CameraBody gCamera;
extern LevelRecord gLevels[];
extern s32 gObjectList;
extern LevelSpawnPoint *gCurrentLevel;
extern LevelSpawnPoint *gActiveObject;
extern LevelVec3 gMode1Camera;

/**
 * Start the level named by gEffectState and place the camera in it.
 *
 * With flag 0x20 set, ids 0..3 are remapped to 0x10..0x13. The
 * level's area flag is then set (0x11 for levels 1-3 and 16-19,
 * 0x10 for 4-5, 0x12 for 6,7,8,10,11,13,15; level 0 becomes 0x10
 * once tasks 0x10, 0x11 and 0x1C are all active). After load_level,
 * the camera goes to the current level's spawn point with that
 * level's model active -- or, when the gEntryTotals spawn override is
 * enabled, to the active object's position plus the override offset
 * with the override's model active. Per-level camera adjustments
 * (place_level_camera_and_set_active_model) run last, and the camera position is copied to
 * gMode1Camera.
 */
void start_level_and_place_camera(void) {
    debug_trace_stub(D_20A0B0);
    gLevelId = gEffectState;
    if (flag_is_set(0x20) != 0) {
        switch (gLevelId) {
        case 1:
            gLevelId = 0x11;
            break;
        case 2:
            gLevelId = 0x12;
            break;
        case 3:
            gLevelId = 0x13;
            break;
        case 0:
            gLevelId = 0x10;
            break;
        }
    }
    switch (gLevelId) {
    case 1:
    case 2:
    case 3:
    case 16:
    case 17:
    case 18:
    case 19:
        set_flag(0x11);
        break;
    case 4:
    case 5:
        set_flag(0x10);
        break;
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 13:
    case 15:
        set_flag(0x12);
        break;
    case 0:
        if (task_is_active(0x10) + task_is_active(0x11) + task_is_active(0x1C) == 3) {
            gLevelId = 0x10;
        }
        break;
    case 20:
        break;
    }
    load_level(gLevelId);
    if (gEntryTotals.enabled == 0) {
        LevelSpawnPoint *spawnPoint;
        u8 levelModelId = gLevels[gLevelId].modelId;
        gCamera.activeModelId = levelModelId;
        set_active_model(gObjectList, levelModelId, 1);
        spawnPoint = gCurrentLevel;
        gCamera.pos.x = spawnPoint->pos.x;
        gCamera.pos.y = spawnPoint->pos.y;
        gCamera.pos.z = spawnPoint->pos.z;
        gCamera.vy = spawnPoint->vy;
        gCamera.vx = gCamera.vz = 0.0f;
    } else {
        gCamera.activeModelId = gEntryTotals.modelId;
        set_active_model(gObjectList, gEntryTotals.modelId, 1);
        gCamera.pos.x = gEntryTotals.x + gActiveObject->pos.x;
        gCamera.pos.y = gEntryTotals.y + gActiveObject->pos.y;
        gCamera.pos.z = gEntryTotals.z + gActiveObject->pos.z;
        gCamera.vy = gEntryTotals.vy;
        gCamera.vx = gCamera.vz = 0.0f;
    }
    place_level_camera_and_set_active_model();
    gMode1Camera.x = gCamera.pos.x;
    gMode1Camera.y = gCamera.pos.y;
    gMode1Camera.z = gCamera.pos.z;
}
