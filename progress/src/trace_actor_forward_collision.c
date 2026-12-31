typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x24]; Vec3 pos; f32 unk30; f32 mtx[9]; } Cam;
typedef struct { u8 pad[0x40]; u8 type; u8 pad41[3]; s32 flags; } Obj;
typedef struct { u8 pad[0x38]; f32 height; u8 size; u8 pad3D[0x2F]; } TypeInfo;
void transform_vector(f32, f32, f32, Vec3 *, f32 *);
void trace_collision(Vec3 *, Vec3 *, f32);
extern TypeInfo gWeaponInfo[];
extern s32 gTraceActive;
extern s32 gTraceResult;
extern Cam *gBody;
extern Obj *gActor;

/**
 * Traces a collision segment ahead of the actor (from body position plus type height, along the body
 * matrix facing by the type radius) unless contact queries are on or it is already blocked; a hit sets
 * flag 0x04000000, which clears flag 0x100.
 */
void trace_actor_forward_collision(void)
{
  Vec3 a;
  Vec3 b;
  f32 r_1;
  f32 r_2;
  f32 zero;
  s32 flags = gActor->flags;

  if (!(flags & 0x100000)) {
    if (flags & 0x04000000)
      goto clear;
    r_1 = 0.0f;
    transform_vector(r_1, r_1, r_1, &a, gBody->mtx);
    a.x += gBody->pos.x;
    a.z += gBody->pos.z;
    a.y = (a.y) + ((gBody->pos.y + gWeaponInfo[gActor->type].height));
    zero = r_1;
    r_2 = gWeaponInfo[gActor->type].size;
    transform_vector(zero, zero, r_2, &b, gBody->mtx);
    gTraceActive = 1;
    b.x += a.x;
    b.y += a.y;
    b.z += a.z;
    trace_collision(&a, &b, r_2);
    gTraceActive = 0;
    if (gTraceResult == 1)
      gActor->flags |= 0x04000000;
  }
  if (!(gActor->flags & 0x04000000))
    return;
clear:
  if (gActor->flags & 0x100)
    gActor->flags &= ~0x100;
}

