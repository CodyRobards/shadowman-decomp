/* One 0x40-byte camera-motion record; only its position triple at +0x24 is read here. */
typedef struct {
    char pad_00[0x24];
    f32 position[3];
    char pad_30[0x10];
} CameraMotionRecord;

/* Record list reached through gCameraMotion: count at +0x3E, records at +0x40. */
typedef struct {
    char pad_00[0x3E];
    s16 count;
    CameraMotionRecord *records;
} CameraMotionRecordList;

extern CameraMotionRecordList gCameraMotion;
extern f32 gCameraPos;
void build_extruded_triangle_planes(void *pointA, void *pointB, void *pointC, void *hull);
s32 point_in_extruded_triangle(void *hull, void *point, f32 margin);

/**
 * Builds the mesh of planes for the triangle pointA/pointB/pointC extruded
 * along its normal. If the camera position (gCameraPos, margin 100) lies
 * inside that volume, scan the gCameraMotion records for the first whose
 * position lies inside (margin 18) and return the remaining-count loop
 * counter at that record; return -1 when nothing matches.
 */
s32 find_camera_record_in_extruded_triangle(void *pointA, void *pointB, void *pointC)
{
    f32 recordPosition[3];
    char hull[0x68];
    s32 remaining;
    CameraMotionRecord *record;

    build_extruded_triangle_planes(pointA, pointB, pointC, hull);
    if (point_in_extruded_triangle(hull, &gCameraPos, 100.0f) & 0xFF) {
        remaining = gCameraMotion.count;
        record = gCameraMotion.records;
        while (remaining != 0) {
            remaining--;
            recordPosition[0] = record->position[0];
            recordPosition[1] = record->position[1];
            recordPosition[2] = record->position[2];
            if (point_in_extruded_triangle(hull, recordPosition, 18.0f) & 0xFF) {
                return remaining;
            }
            record++;
        }
    }
    return -1;
}
