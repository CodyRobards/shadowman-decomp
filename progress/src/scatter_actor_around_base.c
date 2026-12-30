s32 randomNext();
void build_rotation_matrix(void *, void *, void *);
void transformVector(f32, f32, f32, void *, void *);
typedef struct { f32 x, y, z; } Vec3;
typedef struct { char pad[0x18]; Vec3 rot; Vec3 out; } Cam;
typedef struct {
  char pad0[0x90]; s16 unk90; char pad92[0xC]; s16 unk9E; s16 unkA0; char padA2[0x1A];
  Vec3 base; Vec3 pos; f32 angle;
} Obj;
extern Cam *gBody;
extern Obj *gActor;

/**
 * Advances the actor's yaw by a fixed step wrapped to range, builds a rotation matrix from it, and
 * places the actor at its base position plus a random offset along the rotated forward axis. Also sets
 * the actor's active flag and a random delay/count value.
 */
void scatter_actor_around_base(void)
{
  s32 rotation[12];
  Vec3 randomOffset;
  Cam *body;
  f32 zeroAngle;
  f32 yaw;

  body = gBody;
  body->rot.x = 0.0f;
  yaw = gActor->angle + *(f32 *)0x214970;
  zeroAngle = body->rot.x;
  if (yaw < zeroAngle)
    yaw += *(f32 *)0x214974;
  if (*(f32 *)0x214978 < yaw)
    yaw -= *(f32 *)0x214978;
  gActor->angle = yaw;
  body->rot.y = yaw;
  body->rot.z = zeroAngle;
  build_rotation_matrix(&body->rot, rotation, &body->out);
  transformVector(zeroAngle, zeroAngle, (f32)(randomNext() % gActor->unk9E), &randomOffset, rotation);
  gActor->pos.x = gActor->base.x + randomOffset.x;
  gActor->pos.y = gActor->base.y + randomOffset.y;
  gActor->pos.z = gActor->base.z + randomOffset.z;
  gActor->unk90 = 1;
  gActor->unkA0 = (randomNext() & 0xFF) + 0x7F;
}

