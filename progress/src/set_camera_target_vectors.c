typedef struct { s32 a, b, c; } V3_;
extern V3_ gCameraImpulseReferencePoint;
extern V3_ gCameraImpulseVelocity;
extern s32 gCameraImpulsePending;

/**
 * Publishes a one-frame camera motion impulse: stores velocity into gCameraImpulseVelocity and the
 * reference point into gCameraImpulseReferencePoint, and sets gCameraImpulsePending so
 * update_camera_motion_impulse applies it once.
 */
void set_camera_target_vectors(V3_ *velocity, V3_ *referencePoint) {
    gCameraImpulsePending = 1;
    gCameraImpulseVelocity = *velocity;
    gCameraImpulseReferencePoint = *referencePoint;
}

