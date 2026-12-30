typedef struct { char pad0[0x3C]; f32 m0; char pad[0xCC-0x40]; f32 sx; f32 sy; char padD4[0xE0-0xD4]; f32 ox; f32 oy; } Cam;
extern Cam *gView;

/**
 * Projects a world point into screen space through the current view (gView):
 * transforms it by the 3x4 matrix at gView+0x3C, divides by the transformed
 * z (the constant at 0x20A1C8 over it), and writes screenPoint as
 * {x*sx*w+ox, -y*sy*w+oy, w}. Returns 1 when w is not negative (point in
 * front of the camera), else 0.
 */
s32 project_point_to_screen(f32 *worldPoint, f32 *screenPoint) {
    Cam *view = gView;
    f32 *viewMatrix;
    f32 worldX = worldPoint[0];
    f32 worldY = worldPoint[1];
    f32 worldZ = worldPoint[2];
    f32 perspectiveScale, transformedX, transformedY, transformedZ;
    s32 inFront;
    viewMatrix = (f32 *)((char *)view + 0x3C);
    transformedX = worldX * view->m0 + worldY * viewMatrix[1] + worldZ * viewMatrix[2] + viewMatrix[9];
    transformedY = worldX * viewMatrix[3] + worldY * viewMatrix[4] + worldZ * viewMatrix[5] + viewMatrix[10];
    transformedZ = worldX * viewMatrix[6] + worldY * viewMatrix[7] + worldZ * viewMatrix[8] + viewMatrix[11];
    perspectiveScale = *(const f32 *)0x20A1C8 / transformedZ;
    screenPoint[0] = transformedX * view->sx * perspectiveScale + view->ox;
    inFront = 0;
    screenPoint[1] = -transformedY * view->sy * perspectiveScale + view->oy;
    screenPoint[2] = perspectiveScale;
    if (!(perspectiveScale < 0.0f)) {
        inFront = 1;
    }
    return inFront;
}
