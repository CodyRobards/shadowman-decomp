extern s32 multiply_3x4_matrices(void *, void *, void *);
extern void build_yaw_matrix(f32);
extern void update_object_rotation_matrix(void *);
extern void notify_first_camera_contact_object(void);
extern u8 gYawMatrix[];
extern f32 gUnderwaterYawAngle;
extern u8 gCameraSweep[];
extern u8 gCamera[];
extern s32 gUnderwater;

/**
 * Commits the collision-swept camera transform. First runs the contact scan (notify_first_camera_contact_object), copies
 * the sweep result's previous position (gCameraSweep+0x54) and position (+0x48) into gCamera (+0xC and
 * +0x24), rebuilds the camera rotation matrix, and - while underwater with a nonzero
 * gUnderwaterYawAngle - twists that matrix by the yaw angle; otherwise clears the yaw angle.
 */
void apply_camera_sweep_transform(void) {
    u8 *sweepResult;
    u8 *camera;
    void *cameraMatrix;
    f32 prevX, prevY, prevZ, posX, posY, posZ;

    notify_first_camera_contact_object();
    sweepResult = gCameraSweep;
    camera = gCamera;
    prevX = *(f32 *)(sweepResult + 0x54);
    prevY = *(f32 *)(sweepResult + 0x58);
    prevZ = *(f32 *)(sweepResult + 0x5C);
    posX = *(f32 *)(sweepResult + 0x48);
    posY = *(f32 *)(sweepResult + 0x4C);
    posZ = *(f32 *)(sweepResult + 0x50);
    *(f32 *)(camera + 0xC) = prevX;
    *(f32 *)(camera + 0x14) = prevZ;
    *(f32 *)(camera + 0x10) = prevY;
    *(f32 *)(camera + 0x24) = posX;
    *(f32 *)(camera + 0x28) = posY;
    *(f32 *)(camera + 0x2C) = posZ;
    update_object_rotation_matrix(camera);
    if ((gUnderwater != 0) && (gUnderwaterYawAngle != 0.0f)) {
        build_yaw_matrix(gUnderwaterYawAngle);
        cameraMatrix = camera + 0x34;
        multiply_3x4_matrices(cameraMatrix, gYawMatrix, cameraMatrix);
        return;
    }
    gUnderwaterYawAngle = 0.0f;
}
