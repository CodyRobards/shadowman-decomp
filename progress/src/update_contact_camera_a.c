#define RO(addr) (*(f32 *)(addr))
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V3;
typedef struct 
{
  s32 state;
  s32 unk04;
  s32 dir;
  V3 target;
} CamState;
typedef struct 
{
  V3 pos;
  u8 pad0C[0x10];
  f32 rotY;
  u8 pad20[4];
  V3 unk24;
  u8 pad30[4];
  f32 mtx[3][3];
  u8 pad58[0x14];
  CamState *state;
} Actor;
typedef struct 
{
  u8 pad00[8];
  Actor *actor;
} Obj;
typedef struct 
{
  u8 pad00[0x1C];
  f32 rotY;
  u8 pad20[4];
  V3 pos;
} Cam;
typedef struct 
{
  s32 a;
  Actor *actor;
  s32 c;
} Entry;
typedef struct 
{
  u8 pad000[0x160];
  s32 unk160;
  u8 pad164[0x12];
  s16 unk176;
  s16 unk178;
} Game;
extern Cam gCamera;
extern s32 gCameraMotion;
extern Game gContacts;
extern Entry gContactEntries[];
extern s32 gActiveModel;
extern V3 gCameraOffset;
f32 sqrtf(f32, f32);
f32 fabsf(f32);
void clear_slot_actors(s32);
void start_motion(void *, void *, s32, s32, s32, s32);
/**
 * Contact-camera variant: in states 0/7, if the actor is near the camera and is the current contact
 * entry, compares camera yaw with the actor's facing; when aligned within tolerance it switches the
 * state to 2, starts camera motion (mode 0x50), snaps camera yaw, and nudges the camera position along
 * the actor's forward vector, recording the offset.
 */
void update_contact_camera_a(Obj *arg0)
{
  f32 __repair_pin_0 = 0.0f;
  Actor *a = arg0->actor;
  CamState *s = a->state;
  V3 rot;
  V3 v;
  V3 out;
  V3 delta;
  f32 fullTurn;
  f32 diff;
  f32 speed;
  s32 dir;
  Entry *e;
  f32 dx;
  f32 dy;
  f32 dz;
  f32(*m)[3];
  Cam *cam;
  if ((s->state == 0) || (s->state == 7))
  {
    dx = a->pos.x - gCamera.pos.x;
    dy = a->pos.y - gCamera.pos.y;
    dz = a->pos.z - gCamera.pos.z;
    if ((((((dx * dx) + (dy * dy)) + (dz * dz)) < RO(0x202FD4)) && (gContacts.unk160 != 0)) && (gContacts.unk176 != 0))
    {
      gActiveModel = gContactEntries[gContacts.unk178].a;
      if (gContactEntries[gContacts.unk178].actor == a)
      {
        delta.x = a->pos.x - gCamera.pos.x;
        delta.z = a->pos.z - gCamera.pos.z;
        rot.y = sqrtf(delta.x, delta.z) * RO(0x202FD8);
        fullTurn = RO(0x202FDC);
        diff = fabsf(gCamera.rotY - rot.y);
        if (fullTurn < diff)
        {
          diff -= fullTurn;
        }
        if ((diff < RO(0x202FE0)) || (RO(0x202FE4) < diff))
        {
          clear_slot_actors(1);
          diff = fabsf(gCamera.rotY - a->rotY);
          if (fullTurn <= diff)
          {
            f32 f = fullTurn;
            do
            {
              diff -= f;
            }
            while (f <= diff);
          }
          while (diff < (__repair_pin_0 = 0.0f))
          {
            diff += RO(0x202FE8);
          }

          if ((diff < RO(0x202FEC)) && (RO(0x202FF0) < diff))
          {
            s->state = 2;
            s->target = a->unk24;
            start_motion(&gCamera, &gCameraMotion, 0x50, 10, 0, 2);
            do
            {
 do { (cam = &gCamera)->rotY = a->rotY - RO(0x202FF4); } while (0);
              speed = RO(0x202FF8);
            }
            while (0);
            dir = 1;
          }
          else
            if ((diff < RO(0x202FFC)) || (RO(0x203000) < diff))
          {
            do
            {
              s->state = 2;
              s->target = a->unk24;
              start_motion(&gCamera, &gCameraMotion, 0x50, 10, 0, 2);
            }
            while (0);
            do
            {
              (cam = &gCamera)->rotY = a->rotY;
            }
            while (0);
            speed = RO(0x203004);
            dir = -1;
          }
          else
          {
            return;
          }
          s->dir = dir;
          v.x = 0.0f;
          v.y = 0.0f;
          v.z = speed;
          m = a->mtx;
          out.x = m[0][2] * v.z;
          out.y = m[1][2] * v.z;
          out.z = m[2][2] * v.z;
          out.x += a->pos.x;
          out.y += a->pos.y;
          {
            f32 z = out.z + a->pos.z;
            f32 xDiff = out.x - cam->pos.x;
            f32 yDiff = out.y - cam->pos.y;
            f32 zDiff;
            gCameraOffset.x = xDiff;
            zDiff = z - cam->pos.z;
            gCameraOffset.y = yDiff;
            out.z = z;
            cam->pos = out;
            gCameraOffset.z = zDiff;
          }
        }
      }
    }
  }
}

