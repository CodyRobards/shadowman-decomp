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
extern V3_477A0 D_80073318;
extern V3_477A0 D_80073350;
extern s32 D_80073364;
extern f32 gFrameDelta;
extern S_75568 gCamera;
extern V3_477A0 gMotionImpulse;

/**
 * One-shot camera impulse: while pending flag D_80073364 is set, advances the camera's third vector by
 * D_80073350 * frame delta, computes the frame-scaled cross product of the scaled velocity with
 * (camera position - reference point), stores it as gMotionImpulse, and clears the flag.
 */
void update_camera_motion_impulse(void)
{
  V3_477A0 scaledVelocity;
  V3_477A0 crossResult;
  V3_477A0 diff;
  S_75568 *camera;
  V3_477A0 *referencePoint;
  if (D_80073364)
  {
    scaledVelocity.x = D_80073350.x * (*((f32 *) 0x202C74));
    scaledVelocity.y = D_80073350.y * (*((f32 *) 0x202C74));
    scaledVelocity.z = D_80073350.z * (*((f32 *) 0x202C74));
    referencePoint = &D_80073318;
    camera = &gCamera;
    camera->unk18.x += D_80073350.x * gFrameDelta;
    camera->unk18.y += D_80073350.y * gFrameDelta;
    camera->unk18.z += D_80073350.z * gFrameDelta;
    diff.x = camera->unk24.x - referencePoint->x;
    diff.y = camera->unk24.y - referencePoint->y;
    diff.z = camera->unk24.z - referencePoint->z;
    vector_cross_product(&scaledVelocity, &diff, &crossResult);
    D_80073364 = 0;
    gMotionImpulse.x = gFrameDelta * crossResult.x;
    gMotionImpulse.y = gFrameDelta * crossResult.y;
    gMotionImpulse.z = gFrameDelta * crossResult.z;
  }
}
