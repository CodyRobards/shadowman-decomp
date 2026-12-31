typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V3_477A0;
typedef struct 
{
  V3_477A0 unk0;
  V3_477A0 unkC;
  V3_477A0 unk18;
  V3_477A0 unk24;
} S_75568;
void vector_cross_product(V3_477A0 *, V3_477A0 *, V3_477A0 *);
extern V3_477A0 gCameraImpulseReferencePoint;
extern V3_477A0 gCameraImpulseVelocity;
extern s32 gCameraImpulsePending;
extern f32 gFrameDelta;
extern S_75568 gCamera;
extern V3_477A0 gMotionImpulse;

/**
 * One-shot camera impulse: while pending flag gCameraImpulsePending is set, advances the camera's third vector by
 * gCameraImpulseVelocity * frame delta, computes the frame-scaled cross product of the scaled velocity with
 * (camera position - reference point), stores it as gMotionImpulse, and clears the flag.
 */
void update_camera_motion_impulse(void)
{
  V3_477A0 scaledVelocity;
  V3_477A0 crossResult;
  V3_477A0 diff;
  S_75568 *camera;
  V3_477A0 *referencePoint;
  if (gCameraImpulsePending)
  {
    scaledVelocity.x = gCameraImpulseVelocity.x * (*((f32 *) 0x202C74));
    scaledVelocity.y = gCameraImpulseVelocity.y * (*((f32 *) 0x202C74));
    scaledVelocity.z = gCameraImpulseVelocity.z * (*((f32 *) 0x202C74));
    referencePoint = &gCameraImpulseReferencePoint;
    camera = &gCamera;
    camera->unk18.x += gCameraImpulseVelocity.x * gFrameDelta;
    camera->unk18.y += gCameraImpulseVelocity.y * gFrameDelta;
    camera->unk18.z += gCameraImpulseVelocity.z * gFrameDelta;
    diff.x = camera->unk24.x - referencePoint->x;
    diff.y = camera->unk24.y - referencePoint->y;
    diff.z = camera->unk24.z - referencePoint->z;
    vector_cross_product(&scaledVelocity, &diff, &crossResult);
    gCameraImpulsePending = 0;
    gMotionImpulse.x = gFrameDelta * crossResult.x;
    gMotionImpulse.y = gFrameDelta * crossResult.y;
    gMotionImpulse.z = gFrameDelta * crossResult.z;
  }
}
