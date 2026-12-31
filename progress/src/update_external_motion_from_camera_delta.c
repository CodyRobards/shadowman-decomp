typedef struct { char pad[0x24]; f32 x; f32 y; f32 z; } TargetPos;
typedef struct { f32 x; f32 y; f32 z; } Vec3f;
extern TargetPos gCamera;
extern Vec3f gExternalMotion;

/**
 * Takes the object pointed to by entry+8, computes its X/Z offset
 * from the camera position (gCamera, position at +0x24), and adds
 * that offset scaled by the pool constant at 0x2030F0 to
 * gExternalMotion.x/z (y is untouched). The volatile stackDelta
 * copies are never read back; they are kept as they are for the
 * match.
 */
void update_external_motion_from_camera_delta(void *entry) {
    volatile f32 stackDelta[3];
    f32 scale;
    f32 dx, dz;
    TargetPos *target = *(TargetPos **)((char *)entry + 8);

    dx = gCamera.x - target->x;
    stackDelta[0] = dx;
    scale = *(f32 *)0x2030F0;
    dz = gCamera.z - target->z;
    stackDelta[2] = dz;
    gExternalMotion.x = gExternalMotion.x + dx * scale;
    gExternalMotion.z = gExternalMotion.z + dz * scale;
}
