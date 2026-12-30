typedef struct { s32 x, y, z; } Vec3Words;
extern void update_water_effects();
void apply_rising_platform_motion(s32);
extern s32 gImpulseOffsetVec[];
extern f32 gWaterLevel;
extern f32 gCameraTransform[];
extern s32 gActiveRisingPlatform;
extern f32 gMotionImpulse[];

/**
 * Refreshes the camera's vertical motion impulse for water/platform contact.
 *
 * Snapshots the offset vector at gImpulseOffsetVec, runs the per-frame water
 * update, and - while gMotionImpulse.y is still zero - first lets a rising
 * or falling platform the camera is inside of push the impulse up or down by
 * the frame delta (apply_rising_platform_motion). It then transforms the
 * snapshot by the camera rotation matrix (gCameraTransform[1..9], the matrix
 * at gCamera+0x34) and stores gWaterLevel - (camera Y + rotated Y) into
 * gMotionImpulse.y, i.e. how far the transformed point sits below the water
 * surface. Three floats before the matrix (cameraMatrix[-3]) is gCameraPosY.
 */
void update_water_impulse(void) {
    Vec3Words snapshot;
    f32 rotated[3];
    f32 *cameraMatrix;
    f32 vecX, vecY, vecZ;
    Vec3Words *snapshotWords;

    *(Vec3Words *)&snapshot = *(Vec3Words *)&gImpulseOffsetVec[0];
    update_water_effects();
    if (gMotionImpulse[1] == 0.0f) {
        if (gActiveRisingPlatform != 0) {
            apply_rising_platform_motion(gActiveRisingPlatform);
        }
        snapshotWords = &snapshot;
        cameraMatrix = &gCameraTransform[1];
        vecX = *(f32 *)&snapshotWords->x;
        vecY = *(f32 *)&snapshotWords->y;
        vecZ = *(f32 *)&snapshotWords->z;
        rotated[0] = vecX * cameraMatrix[0] + vecY * cameraMatrix[1] + vecZ * cameraMatrix[2];
        rotated[1] = vecX * cameraMatrix[3] + vecY * cameraMatrix[4] + vecZ * cameraMatrix[5];
        rotated[2] = vecX * cameraMatrix[6] + vecY * cameraMatrix[7] + vecZ * cameraMatrix[8];
        gMotionImpulse[1] = gWaterLevel - (cameraMatrix[-3] + rotated[1]);
    }
}
