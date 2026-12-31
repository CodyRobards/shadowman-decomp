typedef struct { unsigned char pad_0[100]; void *cameraObject; unsigned char pad_68[24]; void *textureBuffer; } CameraObjectState;
typedef struct { unsigned char pad_0[0x48]; void *motionObject; void *motionBuffer; } CameraMotionState;
s32 free_texture_heap_slots_for_owner(void *);
extern s32 gCameraObjectLoaded;
extern void *gDefaultCameraTextureBuffer;
extern void *gDefaultCameraObject;
extern void *gDefaultCameraMotionObject;
extern void *gDefaultCameraMotionBuffer;
extern CameraMotionState gCameraMotion;
extern CameraObjectState gCamera;

/**
 * Undoes setup_camera_object_and_textures: if the camera object was
 * loaded (gCameraObjectLoaded), frees the texture-heap slots owned by
 * the camera object (+0x64), its texture buffer (+0x80) and the two
 * camera-motion pointers (+0x48/+0x4C), clears the loaded flag and
 * zeroes the two s16s at camera-object +80/+82. Either way it then
 * points gCamera and gCameraMotion back at their default objects/
 * buffers held in the gDefaultCameraTextureBuffer..60 defaults.
 */
void restore_default_camera_pointers(void)
{
  s16 *objectCounts;
    if (gCameraObjectLoaded != 0) {
        free_texture_heap_slots_for_owner(gCamera.cameraObject);
        free_texture_heap_slots_for_owner(gCameraMotion.motionObject);
        free_texture_heap_slots_for_owner(gCameraMotion.motionBuffer);
        free_texture_heap_slots_for_owner(gCamera.textureBuffer);
        gCameraObjectLoaded = 0;
        objectCounts = (s16 *)((char *)gCamera.cameraObject + 80);
        *(s16 *)((char *)gCamera.cameraObject + 82) = 0;
        *objectCounts = 0;
    }
    gCamera.cameraObject = gDefaultCameraObject;
    gCamera.textureBuffer = gDefaultCameraTextureBuffer;
    gCameraMotion.motionObject = gDefaultCameraMotionObject;
    gCameraMotion.motionBuffer = gDefaultCameraMotionBuffer;
}
