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

void func_8027F888(void)
{
  s32 mtx[12];
  Vec3 v;
  Cam *cam;
  f32 zero;
  f32 a;

  cam = gBody;
  cam->rot.x = 0.0f;
  a = gActor->angle + *(f32 *)0x214970;
  zero = cam->rot.x;
  if (a < zero)
    a += *(f32 *)0x214974;
  if (*(f32 *)0x214978 < a)
    a -= *(f32 *)0x214978;
  gActor->angle = a;
  cam->rot.y = a;
  cam->rot.z = zero;
  build_rotation_matrix(&cam->rot, mtx, &cam->out);
  transformVector(zero, zero, (f32)(randomNext() % gActor->unk9E), &v, mtx);
  gActor->pos.x = gActor->base.x + v.x;
  gActor->pos.y = gActor->base.y + v.y;
  gActor->pos.z = gActor->base.z + v.z;
  gActor->unk90 = 1;
  gActor->unkA0 = (randomNext() & 0xFF) + 0x7F;
}

