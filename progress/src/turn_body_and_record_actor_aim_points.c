typedef struct { f32 x; f32 y; f32 z; } V;
typedef struct { u8 p0[0x1C]; f32 f1C; u8 p1[4]; V v24; } Cam;
typedef struct { u8 p0[0x44]; u32 flags; u8 p1[0x24]; f32 f6C; } St;
extern V gCamera[];
extern Cam *gBody;
extern St *gActor;
void update_object_rotation_matrix(void *);
void turn_body_yaw(f32);
void record_actor_aim_points(V, V, f32);

/**
 * Aim-capture step for the current actor (called via a table). If the actor's +0x6C aim value equals
 * the sentinel float, it saves the body yaw, turns the body by a constant yaw, records the aim points
 * (camera[3] and the body's +0x24 position, with a constant third value) via record_actor_aim_points,
 * then restores the saved yaw and rotation matrix. Otherwise it resets +0x6C to the sentinel and
 * clears the aim-recorded flag (0x400) so the next call can record. Returns the previous +0x6C value
 * either way.
 */
f32 turn_body_and_record_actor_aim_points(void)
{
  f32 previousAimValue = gActor->f6C;
  f32 ret;

  if (previousAimValue == *(f32 *)0x214478)
  {
    f32 savedBodyYaw = gBody->f1C;
    V cameraAimPoint;
    V bodyAimPoint;
    turn_body_yaw(*(f32 *)0x21447C);
    update_object_rotation_matrix(gBody);
    bodyAimPoint.x = gBody->v24.x;
    bodyAimPoint.y = gBody->v24.y;
    bodyAimPoint.z = gBody->v24.z;
    cameraAimPoint.x = gCamera[3].x;
    cameraAimPoint.y = gCamera[3].y;
    cameraAimPoint.z = gCamera[3].z;
    record_actor_aim_points(cameraAimPoint, bodyAimPoint, *(f32 *)0x214480);
    gBody->f1C = savedBodyYaw;
    update_object_rotation_matrix(gBody);
    ret = previousAimValue;
  }
  else
  {
    f32 sentinelValue = *(f32 *)0x214478;
    ret = previousAimValue;
    gActor->f6C = sentinelValue;
    gActor->flags &= ~0x400;
  }
  return ret;
}

