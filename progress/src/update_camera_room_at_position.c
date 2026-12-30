typedef struct {
    s16 field00;
    union {
        s16 objectId;
        struct { u8 objectIdLow; u8 cameraRoom; } byte;
    } id;
    f32 box[6];
} LevelZoneEntry;
typedef struct {
    s32 activeObjectId;
    u8 pad04[8];
    LevelZoneEntry *entries;
    u8 pad10[0x12];
    s16 entryCount;
} CurrentLevel;
typedef struct {
    u8 pad00[0x71];
    u8 room;
} CameraRoomState;
extern CurrentLevel *gCurrentLevel;
extern s32 gObjectList;
extern CameraRoomState gCamera;
volatile long point_inside_box(f32, f32, f32, void *);
s32 set_active_model();

/**
 * Activate the level zone containing the given point, if it is not
 * already active, and record its room byte on the camera.
 *
 * The current level holds a table of 0x1C-byte zone entries at +0xC
 * (entryCount of them at +0x22). Each entry has a type word at +0x00
 * (only type 0 is considered), an object/model id at +0x02 read as a
 * short, the room byte stored on the camera at +0x03, and a bounding
 * box of six floats (x/y/z min and max) at +0x04. When the point lies
 * inside such an entry's box and its id differs from the level's
 * active object id (+0x00), that model is activated with
 * set_active_model and the camera's room byte (+0x71) is set.
 * Called each frame with the camera position (interpolated over
 * substeps by the camera update) so the active model follows the
 * camera between zones.
 */
void update_camera_room_at_position(f32 x, f32 y, f32 z)
{
    LevelZoneEntry *entry;
    s16 objectId;
    s32 entryCount;
    s32 index;

    entryCount = gCurrentLevel->entryCount;
    entry = gCurrentLevel->entries;
    index = 0;
    if (entryCount > 0) {
        do {
            if ((entry->field00 == 0) && (point_inside_box(x, y, z, entry->box) != 0)) {
                objectId = entry->id.objectId;
                if (gCurrentLevel->activeObjectId != objectId) {
                    set_active_model(gObjectList, objectId, 1);
                    gCamera.room = entry->id.byte.cameraRoom;
                }
            }
            entry += 1;
            index += 1;
        } while (index < entryCount);
    }
}
