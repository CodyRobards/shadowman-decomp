extern char gCameraMatrix[];
void transform_vector(f32, f32, f32, void *, void *);
extern void *gCameraTargets;
extern u8 gCameraTransform[];

/**
 * Moves the camera by a local-space offset: transforms (offsetX, offsetY,
 * offsetZ) by gCameraMatrix and adds the result to the camera position
 * floats (the base at gCameraMatrix-0x34, indices 9-11), then subtracts a
 * scaled copy of the original offset from the three s16 target fields at
 * gCameraTargets+0x38..0x3C. The three callers pass fixed preset offsets.
 */
void apply_camera_local_offset(f32 offsetX, f32 offsetY, f32 offsetZ) {
    f32 transformed[3];
    f32 *cameraPos;
    s16 *targetFields;
    f32 posX, posY, posZ;

    transform_vector(offsetX, offsetY, offsetZ, transformed, ((u8 *)&gCameraMatrix));
    offsetX *= *(f32 *)0x217F34;
    offsetY *= *(f32 *)0x217F34;
    offsetZ *= *(f32 *)0x217F34;
    cameraPos = (f32 *)(((u8 *)&gCameraMatrix) - 0x34);
    posX = cameraPos[9] + transformed[0];
    posY = cameraPos[10] + transformed[1];
    posZ = cameraPos[11] + transformed[2];
    cameraPos[9] = posX;
    cameraPos[10] = posY;
    cameraPos[11] = posZ;
    targetFields = gCameraTargets;
    targetFields[0x38 / 2] = targetFields[0x38 / 2] - offsetX;
    targetFields[0x3A / 2] = targetFields[0x3A / 2] - offsetY;
    targetFields[0x3C / 2] = targetFields[0x3C / 2] - offsetZ;
}
