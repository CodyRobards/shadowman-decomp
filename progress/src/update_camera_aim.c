typedef struct { f32 x, y, z; } VecB;

/* Shared actor layout: offset vector at 0xC, yaw at 0x1C, world position at 0x24. */
typedef struct { u8 pad0[0xC]; VecB pos0C; f32 pad18; f32 yaw; u8 pad20[4]; VecB pos; } ActB;

/* Entry of gWeaponInfo: nearDist and range are the near and far reach (both
 * compared as squares), height sits above the actor's feet. */
typedef struct { u8 pad0[0x10]; f32 nearDist; u8 pad14[0x14]; f32 range; u8 pad2C[0xC]; f32 height; u8 pad3C[0x30]; } KindB;

/* Aim state hanging off the actor:
 *   mode   (0x3C) 3 = leave the actor's offset alone
 *   kind   (0x40) index into gWeaponInfo
 *   flags  (0x44) 0x2 range check on, 0x80 yaw nudge on,
 *                 0x800000 set once within nearDist
 *   flags2 (0x48) 0x80 skips this whole update
 *   dist   (0x60) squared distance to the camera
 *   yaw    (0x64) yaw from the camera to the actor */
typedef struct { u8 pad0[0x3C]; u8 mode; u8 pad3D[3]; u8 kind; u8 pad41[3]; s32 flags; s32 flags2; u8 pad4C[0x34]; f32 dist; f32 yaw; } PathB;

/* Body view of the actor: transformed origin at 0x0, world position at 0x24. */
typedef struct { VecB pos0; u8 pad0C[0x18]; VecB pos; } CamB;

/* Actor view: offset vector at 0xC, position at 0x24, aim state at 0x6C. */
typedef struct { u8 pad0[0xC]; VecB pos0C; u8 pad18[0xC]; VecB pos; u8 pad30[0x3C]; PathB *path; } TgtB;

typedef struct { u8 pad0[8]; TgtB *actor; } ObjB;

void calc_angles_to_target(void *, void *, f32 *);
void build_yaw_matrix(f32);
void transform_vec3(void *, void *, void *);
void transform_vector(f32, f32, f32, void *, void *);
extern KindB gWeaponInfo[];
extern s32 gYawMatrix;
extern s32 gInputHeld;
extern s16 gContactsActiveFlag;
extern s32 D_800458F0;
extern CamB *gBody;
extern ActB gCamera;

/**
 * Tracks the camera relative to the actor every frame: it stores the yaw from
 * the camera to the actor and their squared distance (measured from the actor's
 * weapon height) on the actor's aim state. While that state allows it and the
 * actor sits within the weapon's reach, it swings the yaw in 45 or 60 degree
 * steps from the held input, rebuilds the yaw matrix from it, slides the camera's
 * offset back along that yaw, and, unless the aim mode is 3, nudges the actor's
 * offset the same way.
 */
void update_camera_aim(ObjB *obj)
{
  /* rot and move are 16-byte-spaced stack slots; pad24/pad34 keep that layout. */
  VecB angles;
  f32 pad24;
  VecB tmp;
  f32 pad34;
  VecB move;
  TgtB *actor;
  PathB *path;
  KindB *kind;
  f32 dx, dy, dz;
  f32 dist;
  f32 angle;

  actor = obj->actor;
  path = actor->path;
  dx = gCamera.pos.x - gBody->pos.x;
  dz = gCamera.pos.z - gBody->pos.z;
  dy = gCamera.pos.y - (gBody->pos.y + gWeaponInfo[path->kind].height);
  dist = dx * dx + dz * dz + dy * dy;
  if (!(path->flags2 & 0x80)) {
    calc_angles_to_target(&gCamera.pos, &actor->pos, (f32 *)&angles);
    path->yaw = angles.y;
    if (dist != 0.0f) {
      path->dist = dist;
      dx = gCamera.pos.x - gBody->pos0.x;
      dz = gCamera.pos.z - gBody->pos0.z;
      kind = &gWeaponInfo[path->kind];
      dy = gCamera.pos.y - (gBody->pos.y + kind->height);
      dist = dx * dx + dz * dz + dy * dy;
      if (dist < kind->range * kind->range && (path->flags & 2)) {
        if (dist < kind->nearDist * kind->nearDist) {
          path->flags |= 0x800000;
        }
        if (path->flags & 0x80) {
          if (gInputHeld & 2) {
            angle = gCamera.yaw + 180.0f - angles.y;
            angle += 180.0f;
            if (angle < 0.0f) angle += 360.0f;
            if (angle > 360.0f) angle -= 360.0f;
            if (angle > 190.0f) angles.y -= 60.0f;
            else angles.y += 60.0f;
          } else {
            angle = gCamera.yaw - angles.y;
            angle += 180.0f;
            if (angle < 0.0f) angle += 360.0f;
            if (angle > 360.0f) angle -= 360.0f;
            if (angle > 190.0f) angles.y -= 45.0f;
            else angles.y += 45.0f;
          }
          build_yaw_matrix(angles.y);
          if (D_800458F0 == 0) {
            transform_vec3(&gCamera.pos0C, &tmp, &gYawMatrix);
            transform_vector(0.0f, 0.0f, -4.0f, &move, &gYawMatrix);
            gCamera.pos0C.x += move.x;
            gCamera.pos0C.z += move.z;
            if (gCamera.pos0C.y > 0.0f) gCamera.pos0C.y = 0.0f;
            if (gContactsActiveFlag == 0) {
              gCamera.pos0C.z = 0.0f;
              gCamera.pos0C.x = 0.0f;
            }
            if (path->mode != 3) {
              build_yaw_matrix(angles.y + 180.0f);
              transform_vec3(&actor->pos0C, &tmp, &gYawMatrix);
              if (tmp.z > 0.5f) {
                transform_vector(0.0f, 0.0f, -5.0f, &move, &gYawMatrix);
                actor->pos0C.x += move.x;
                actor->pos0C.y += move.y;
                actor->pos0C.z += move.z;
              }
            }
          }
        }
      }
    } else {
      path->dist = 100000000.0f;
    }
  }
}
