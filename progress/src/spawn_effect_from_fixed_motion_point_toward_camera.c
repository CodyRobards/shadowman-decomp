typedef struct { f32 x, y, z; } V3;
void transform_vector(f32, f32, f32, V3 *, void *);
s32 transform_motion_point();
s32 spawn_effect_at();
extern s32 D_217BCC;
extern char *gBody;
extern char gCamera[];
extern s32 D_8007AF84;
extern char *gActor;
/**
 * Spawns an effect at fixed motion point 15 of D_8007AF84, aimed from the actor body toward the
 * camera. The spawn position comes from transforming a zero point through that motion point; the
 * direction is camera position minus body position, lowered by the height-offset constant. The
 * transform_vector result into transformedOffset is computed but never used, a quirk preserved from the
 * original.
 */
void spawn_effect_from_fixed_motion_point_toward_camera(void)
{
  V3 transformedOffset;
  V3 localOffset;
  V3 effectDirection;
  V3 motionPointInput;
  V3 spawnPosition;
  f32 heightOffset;
  char *cameraBase;

  localOffset.x = 0.0f;
  localOffset.y = *(f32 *)(gBody + 0x1C) - *(f32 *)0x215424;
  localOffset.z = 0.0f;
  {
    f32 z = localOffset.x;
    motionPointInput.x = motionPointInput.y = motionPointInput.z = z;
    transform_motion_point(D_8007AF84, 0xF, &motionPointInput, &spawnPosition);
    heightOffset = *(f32 *)0x215428;
    transform_vector(z, z, heightOffset, &transformedOffset, gBody + 0x34);
  }
  cameraBase = gCamera;
  effectDirection.x = *(f32 *)(cameraBase + 0x24) - *(f32 *)(gBody + 0x24);
  effectDirection.y = *(f32 *)(cameraBase + 0x28) - *(f32 *)(gBody + 0x28) - heightOffset;
  effectDirection.z = *(f32 *)(cameraBase + 0x2C) - *(f32 *)(gBody + 0x2C);
  spawn_effect_at(&spawnPosition, &effectDirection, &D_217BCC, 0, 1, *(u8 *)(gActor + 0x40));
}

