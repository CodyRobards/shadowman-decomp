typedef struct { f32 x; f32 y; f32 z; } V;
typedef struct { u8 p0[0x1C]; f32 f1C; u8 p1[4]; V v24; } Cam;
typedef struct { u8 p0[0x44]; u32 flags; u8 p1[0x24]; f32 f6C; } St;
extern V gCamera[];
extern Cam *gBody;
extern St *gActor;
void update_object_rotation_matrix(void *);
void turn_body_yaw(f32);
void record_actor_aim_points(V, V, f32);

f32 func_8027A6A0(void)
{
  f32 old = gActor->f6C;
  f32 ret;

  if (old == *(f32 *)0x214478)
  {
    f32 save = gBody->f1C;
    V a;
    V b;
    turn_body_yaw(*(f32 *)0x21447C);
    update_object_rotation_matrix(gBody);
    b.x = gBody->v24.x;
    b.y = gBody->v24.y;
    b.z = gBody->v24.z;
    a.x = gCamera[3].x;
    a.y = gCamera[3].y;
    a.z = gCamera[3].z;
    record_actor_aim_points(a, b, *(f32 *)0x214480);
    gBody->f1C = save;
    update_object_rotation_matrix(gBody);
    ret = old;
  }
  else
  {
    f32 thr = *(f32 *)0x214478;
    ret = old;
    gActor->f6C = thr;
    gActor->flags &= ~0x400;
  }
  return ret;
}

