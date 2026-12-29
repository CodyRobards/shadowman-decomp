typedef struct { f32 x, y, z; } VecB;
typedef struct { u8 pad0[0xC]; VecB pos0C; f32 pad18; f32 yaw; u8 pad20[4]; VecB pos; } ActB;
typedef struct { u8 pad0[0x10]; f32 near10; u8 pad14[0x14]; f32 range; u8 pad2C[0xC]; f32 height; u8 pad3C[0x30]; } KindB;
typedef struct { u8 pad0[0x3C]; u8 b3C; u8 pad3D[3]; u8 kind; u8 pad41[3]; s32 f44; s32 f48; u8 pad4C[0x34]; f32 dist; f32 yaw; } PathB;
typedef struct { VecB pos0; u8 pad0C[0x18]; VecB pos; } CamB;
typedef struct { u8 pad0[0xC]; VecB pos0C; u8 pad18[0x54]; PathB *path; } TgtB;
typedef struct { u8 pad0[8]; TgtB *actor; } ObjB;
void calcAnglesToTarget(void *, void *, f32 *);
void buildYawMatrix(f32);
void transform_vec3(void *, void *, void *);
void transformVector(f32, f32, f32, void *, void *);
extern KindB gWeaponInfo[];
extern s32 gYawMatrix;
extern s32 gInputHeld;
extern s16 D_80044EC6;
extern s32 D_800458F0;
extern CamB *gBody;
extern ActB gCamera;

void func_802BB6C4(ObjB *arg0)
{
  VecB rot;
  f32 pad24;
  VecB m28;
  f32 pad34;
  VecB move;
  TgtB *actor;
  PathB *path;
  KindB *kind;
  f32 dx, dy, dz;
  f32 dist;
  f32 a;

  actor = arg0->actor;
  path = actor->path;
  dx = gCamera.pos.x - gBody->pos.x;
  dz = gCamera.pos.z - gBody->pos.z;
  dy = gCamera.pos.y - (gBody->pos.y + gWeaponInfo[path->kind].height);
  dist = dx * dx + dz * dz + dy * dy;
  if (!(path->f48 & 0x80)) {
    calcAnglesToTarget(&gCamera.pos, (u8 *)actor + 0x24, (f32 *)&rot);
    path->yaw = rot.y;
    if (dist != 0.0f) {
      path->dist = dist;
      dx = gCamera.pos.x - gBody->pos0.x;
      dz = gCamera.pos.z - gBody->pos0.z;
      kind = &gWeaponInfo[path->kind];
      dy = gCamera.pos.y - (gBody->pos.y + kind->height);
      dist = dx * dx + dz * dz + dy * dy;
      if (dist < kind->range * kind->range && (path->f44 & 2)) {
        if (dist < kind->near10 * kind->near10) {
          path->f44 |= 0x800000;
        }
        if (path->f44 & 0x80) {
          if (gInputHeld & 2) {
            a = gCamera.yaw + 180.0f - rot.y;
            a += 180.0f;
            if (a < 0.0f) a += 360.0f;
            if (a > 360.0f) a -= 360.0f;
            if (a > 190.0f) rot.y -= 60.0f;
            else rot.y += 60.0f;
          } else {
            a = gCamera.yaw - rot.y;
            a += 180.0f;
            if (a < 0.0f) a += 360.0f;
            if (a > 360.0f) a -= 360.0f;
            if (a > 190.0f) rot.y -= 45.0f;
            else rot.y += 45.0f;
          }
          buildYawMatrix(rot.y);
          if (D_800458F0 == 0) {
            transform_vec3(&gCamera.pos0C, &m28, &gYawMatrix);
            transformVector(0.0f, 0.0f, -4.0f, &move, &gYawMatrix);
            gCamera.pos0C.x += move.x;
            gCamera.pos0C.z += move.z;
            if (gCamera.pos0C.y > 0.0f) gCamera.pos0C.y = 0.0f;
            if (D_80044EC6 == 0) {
              gCamera.pos0C.z = 0.0f;
              gCamera.pos0C.x = 0.0f;
            }
            if (path->b3C != 3) {
              buildYawMatrix(rot.y + 180.0f);
              transform_vec3(&actor->pos0C, &m28, &gYawMatrix);
              if (m28.z > 0.5f) {
                transformVector(0.0f, 0.0f, -5.0f, &move, &gYawMatrix);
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
