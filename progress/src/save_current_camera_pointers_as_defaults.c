extern s32 gCameraObjectLoaded;
extern void *gDefaultCameraObject;
extern void *gDefaultCameraTextureBuffer;
extern void *gDefaultCameraMotionObject;
extern void *gDefaultCameraMotionBuffer;
extern ShadowmanCameraObject gCamera;
extern ShadowmanCameraMotion gCameraMotion;

/**
 * Stash the camera's current object/texture-buffer pointers and the
 * camera-motion object/buffer pointers into the gDefault* globals,
 * and clear gCameraObjectLoaded. Called by start_level_entry at the
 * start of a level entry; restore_default_camera_pointers later frees
 * the loaded objects and points gCamera/gCameraMotion back at these
 * saved defaults.
 */
void save_current_camera_pointers_as_defaults(void) {
    gCameraObjectLoaded = 0;
    gDefaultCameraObject = gCamera.cameraObject;
    gDefaultCameraTextureBuffer = gCamera.textureBuffer;
    gDefaultCameraMotionObject = gCameraMotion.motionObject;
    gDefaultCameraMotionBuffer = gCameraMotion.motionBuffer;
}
