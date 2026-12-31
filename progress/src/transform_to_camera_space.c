s32 build_yaw_matrix(f32);
s32 transform_vec3(f32 *, void *, s32 *);
extern s32 gYawMatrix;
extern void *gView;
extern s32 gCameraModeIndex;
extern s32 gCamera;
typedef struct { f32 x,y,z; } Vec3;
typedef struct { f32 f[16]; } Matrix;
void transform_to_camera_space(Vec3 *outCameraSpace, Vec3 *worldPosition) {
    f32 worldX,worldY,worldZ;
    Matrix *viewMatrix;
    if (gView != 0) {
        if (gCameraModeIndex != 0) {
            viewMatrix = (Matrix *)((char *)gView + 0x3C);
            worldX = (f32)worldPosition->x; worldY = (f32)worldPosition->y; worldZ = (f32)worldPosition->z;
            outCameraSpace->x = worldX * viewMatrix->f[0] + worldY * viewMatrix->f[1] + worldZ * viewMatrix->f[2] + viewMatrix->f[9];
            outCameraSpace->y = worldX * viewMatrix->f[3] + worldY * viewMatrix->f[4] + worldZ * viewMatrix->f[5] + viewMatrix->f[10];
            outCameraSpace->z = worldX * viewMatrix->f[6] + worldY * viewMatrix->f[7] + worldZ * viewMatrix->f[8] + viewMatrix->f[11];
        } else {
            f32 relativePosition[3];
            f32 *cameraFloats = (f32 *)&gCamera;
            relativePosition[0] = (f32)worldPosition->x - cameraFloats[9];
            relativePosition[1] = (f32)worldPosition->y - cameraFloats[10];
            relativePosition[2] = (f32)worldPosition->z - cameraFloats[11];
            build_yaw_matrix(cameraFloats[7]);
            transform_vec3(relativePosition, outCameraSpace, &gYawMatrix);
        }
    } else {
        *outCameraSpace = *worldPosition;
    }
}
