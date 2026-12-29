typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} Vec; /* a plain 3-float vector */

/* Per-object script state driven by the contact update. */
typedef struct
{
  s32 mode;       /* 0 idle, 2 camera framing in progress */
  s32 unk04;
  s32 direction;  /* which side the camera was placed on */
  Vec origin;
} State;

/* The world object this update runs for. */
typedef struct
{
  Vec pos;
  u8 unk0C[0x10];
  f32 yaw;
  u8 unk20[4];
  Vec anchor;     /* point the camera framing is anchored to */
  u8 unk30[4];
  f32 basis[3][3]; /* orientation matrix the offsets are transformed by */
  u8 unk58[0x14];
  State *state;
} Actor;

typedef struct
{
  u8 unk00[8];
  Actor *actor;
} Object;

/* The contact/trigger controller: which registered contact is active. */
typedef struct
{
  u8 unk00[0x160];
  s32 active;
  u8 unk164[0x12];
  s16 enabled;
  s16 index;      /* index into gContactEntries */
} Control;

/* One entry of the contact table: the id it carries and its actor. */
typedef struct
{
  s32 id;
  Actor *actor;
  s32 unk08;
} Entry;

typedef struct
{
  u8 unk00[0x1C];
  f32 yaw;
  u8 unk20[4];
  Vec pos;
} Camera;

/* Camera motion slot: the motion id currently playing (0x90 = shake). */
typedef struct
{
  u8 unk00[4];
  s16 anim;
} Animation;
extern Control gContacts;
extern Entry gContactEntries[];
extern s32 gCameraEventFlags;
extern s32 gActiveModel;
extern Animation gCameraMotion;
extern Camera gCamera;
extern u8 gCameraPos[];
extern Vec gCameraOffset;
f32 sqrtf(f32, f32);
void func_80109DB4(s32);
void start_motion(void *, void *, s32, s32, s32, s32);
void add_camera_shake(f32, void *, s32, s32);
void spawn_effect_once(s32, s32);
void clear_slot_actors(s32);
/**
 * Runs this object's contact camera event.
 *
 * When this object's actor is the contact currently selected in gContacts and
 * camera events are enabled (gCameraEventFlags & 1), and the actor lies within
 * 30 degrees of the view direction and 172 units of the camera, it cuts to a
 * framing shot: clears the slot, bursts two effects, starts camera motion 0x50
 * and drops the camera 190 units in front of or behind the actor (yaw offset by
 * 180 degrees when approaching from behind), recording the move in
 * gCameraOffset. Otherwise it starts the 0x90 camera motion if it is not
 * already playing.
 */
void update_contact_camera(Object *obj)
{
  Vec offset;
  Vec result;
  struct
  {
    f32 unk38;
    f32 angle;
    f32 unk40[2];
    f32 dx;
    f32 unk4C;
    f32 dz;
    f32 unk54;
  } scratch;
  Actor *actor = obj->actor;
  State *state = actor->state;
  Control *control;
  Entry *entries;
  s32 id;
  Entry *entry;
  Actor *selected;
  Camera *cam;
  f32 x;
  f32 y;
  f32 z;
  f32 zAngle;
  f32 dist;
  f32 turn;
  f32 diff;
  s32 intDiff;
  f32 step;
  s32 direction;
  f32 (*basis)[3];
  f32 oy;
  f32 oz;
  f32 newX;
  f32 newY;
  f32 newZ;
  f32 deltaZ;
  Vec *delta;
  Animation *anim;
  u8 *arg;
  f32 fz;

  if (state->mode != 0)
  {
    return;
  }
  control = &gContacts;
  if ((!control->active) || (!control->enabled))
  {
    return;
  }
  entries = gContactEntries;
  entry = entries + control->index;
  id = entry->id;
  selected = entry->actor;
  gActiveModel = id;
  if (selected != actor)
  {
    return;
  }
  if (gCameraEventFlags & 1)
  {
    cam = &gCamera;
    x = actor->pos.x - cam->pos.x;
    y = actor->pos.y - cam->pos.y;
    z = actor->pos.z - cam->pos.z;
    scratch.dx = x;
    zAngle = actor->pos.z - cam->pos.z;
    scratch.dz = zAngle;
    dist = ((x * x) + (y * y)) + (z * z);
    {
      /* angle from the camera to the actor, in degrees */
      f32 a = sqrtf(x, zAngle) * 57.295776f;
      turn = 360.0f;
      diff = __builtin_fabsf(cam->yaw - a);
      scratch.angle = a;
      if (turn < diff)
      {
        diff -= turn;
      }
    }
    if (!((diff < 30.0f) || (330.0f < diff)))
    {
      return;
    }
    if (!(dist < 29584.0f))
    {
      return;
    }
    clear_slot_actors(1);
    spawn_effect_once(1, 9);
    spawn_effect_once(1, 0xD);
    intDiff = (s32) (cam->yaw - actor->yaw);
    if (intDiff < 0)
    {
      intDiff = -intDiff;
    }
    diff = (f32) intDiff;
    if (turn <= diff)
    {
      f32 loopTurn = turn;
      do
      {
        diff -= loopTurn;
      }
      while (loopTurn <= diff);
    }
    if (diff < 0.0f)
    {
      f32 fullTurn = 360.0f;
      loop_1:
      {
        diff += fullTurn;
      }

      do
      {
        if (diff < 0.0f)
        {
          goto loop_1;
        }
      }
      while (0);
    }
    {
      if ((diff < 200.0f) && (160.0f < diff))
      {
        Vec *offsetPtr;
        f32 oy;
        f32 oz;
        f32 (*basis)[3];
        f32 newX;
        f32 newY;
        f32 newZ;
        f32 fz;

        state->mode = 2;
        state->origin = actor->anchor;
        start_motion(&gCamera, &gCameraMotion, 0x50, 0xA, 0, 2);
        do
        {
          cam = &gCamera;
          cam->yaw = actor->yaw - 180.0f;
        } while (0);
        state->direction = 1;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 190.0f;
        offsetPtr = &offset;
        basis = actor->basis;
        oy = offsetPtr->y;
        oz = offsetPtr->z;
        result.x = (oy * basis[0][1]) + (oz * basis[0][2]);
        result.y = (oy * basis[1][1]) + (oz * basis[1][2]);
        result.z = (oy * basis[2][1]) + (oz * basis[2][2]);

        result.x += actor->pos.x;
        result.y += actor->pos.y;
        fz = result.z + actor->pos.z;
        newX = result.x - cam->pos.x;
        newY = result.y - cam->pos.y;
        gCameraOffset.x = newX;
        newZ = fz - cam->pos.z;
        gCameraOffset.y = newY;
        result.z = fz;
        cam->pos = result;
        gCameraOffset.z = newZ;
      }
      else if ((diff < 20.0f) || (340.0f < diff))
      {
        Vec *offsetPtr;
        f32 oy;
        f32 oz;
        f32 (*basis)[3];
        f32 newX;
        f32 newY;
        f32 newZ;
        f32 fz;

        state->mode = 2;
        state->origin = actor->anchor;
        start_motion(&gCamera, &gCameraMotion, 0x50, 0xA, 0, 2);
        cam = &gCamera;
        do
        {
          cam->yaw = actor->yaw;
          state->direction = -1;
          offset.x = 0.0f;
          offset.y = 0.0f;
          offset.z = -190.0f;
          offsetPtr = &offset;
          basis = actor->basis;
          oy = offsetPtr->y;
          oz = offsetPtr->z;
          result.x = (oy * basis[0][1]) + (oz * basis[0][2]);
          result.y = (oy * basis[1][1]) + (oz * basis[1][2]);
          result.z = (oy * basis[2][1]) + (oz * basis[2][2]);

          result.x += actor->pos.x;
          result.y += actor->pos.y;
          fz = result.z + actor->pos.z;
          newX = result.x - cam->pos.x;
          newY = result.y - cam->pos.y;
          gCameraOffset.x = newX;
          newZ = fz - cam->pos.z;
          gCameraOffset.y = newY;
          result.z = fz;
          cam->pos = result;
          gCameraOffset.z = newZ;
        } while (0);
      }
    }
  }
  else
  {
    anim = &gCameraMotion;
    if (anim->anim != 0x90)
    {
      func_80109DB4(0);
      arg = gCameraPos;
      add_camera_shake(1000.0f, arg, 3, 0);
      start_motion(arg - 0x24, anim, 0x90, 0xA, 0, 2);
    }
  }
}
