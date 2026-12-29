typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec662B4;
typedef struct 
{
  u8 pad0[4];
  u16 flags;
  u8 pad6[0x32];
} Entry662B4;
typedef struct 
{
  u8 pad0[4];
  s16 index;
  u8 pad6[0x2A];
  Entry662B4 *entries;
} Model662B4;
typedef struct 
{
  u8 pad0[0x78];
  s32 active;
  u8 pad7C[4];
  Vec662B4 position;
} Camera662B4;
typedef struct 
{
  u8 pad0[0x18];
  Vec662B4 position;
  f32 rotation[3];
} Object662B4;
typedef struct 
{
  u8 pad0[4];
  f32 matrix[3][3];
} Matrix662B4;
extern s32 func_80108B30(void);
extern s32 play_sound_at(s32, s32, s16);
extern s16 D_216C08;
extern void func_80109DB4();
extern void setMem(void *, s32, s32);
extern void queue_camera_command(s32, f32, f32, f32);
extern void func_8023B714(Vec662B4 *, f32 (*)[3], f32 *);
extern void transform_motion_point(void *, s32, void *, void *);
extern f32 trace_sweep(void *, void *, f32);
extern void get_aim_direction(s32, void *, void *);
extern void offset_in_view_space(f32 *, s32);
extern s32 get_state_value(s32);
extern void func_8026B618(s32, s8);
extern void func_8026B718(s32, s8);
extern s32 spawn_effect_at(Vec662B4 *, Vec662B4 *, void *, s32, s32, s32);
extern void play_indexed_sound(void *, s32);
extern char gCameraEffectDef[];
extern s32 D_800458F0;
extern Vec662B4 *gView;
extern Camera662B4 gSweepState;
extern s32 gTraceMode;
extern s32 gAltViewActive;
extern s32 D_80075508[];
extern Model662B4 gCameraMotion;
extern Object662B4 gCamera;
extern char gCameraPos[];
extern Matrix662B4 D_80075598;
extern s32 gUnderwater;
extern Vec662B4 D_8007BB10;
extern s32 gAimTargets[];
extern u8 gEffectState[];
void update_camera_effect(s32 arg0)
{
  Vec662B4 dir;
  Vec662B4 pos;
  Vec662B4 vel;
  Vec662B4 first;
  Vec662B4 second;
  f32 matrix[4][3];
  Vec662B4 origin;
  f32(*m)[3];
  Vec662B4 *in;
  Vec662B4 *op;
  f32 speed;
  s32 result;
  setMem(&first, 0, sizeof(first));
  setMem(&second, 0, sizeof(second));
  switch (arg0)
  {
    case 0:
      dir = first;
      transform_motion_point(&gCameraMotion, 9, &dir, &pos);
      break;

    case 1:
      dir = second;
      transform_motion_point(&gCameraMotion, 13, &dir, &pos);
      break;

  }

  speed = *((f32 *) 0x20DEE4);
  dir.x = 0.0f;
  dir.y = 0.0f;
  dir.z = speed;
  if (gAltViewActive != 0)
  {
    f32 x;
    f32 y;
    f32 z;
    pos = *gView;
    offset_in_view_space(&pos.x, arg0);
    x = D_8007BB10.x - pos.x;
    y = D_8007BB10.y - pos.y;
    z = D_8007BB10.z - pos.z;
    vel.x = x;
    vel.y = y;
    vel.z = z;
  }
  else
    if (gAimTargets[arg0] != 0)
  {
    f32 x;
    f32 y;
    f32 z;
    get_aim_direction(arg0, &vel, &pos);
    x = vel.x * speed;
    y = vel.y * speed;
    z = vel.z * speed;
    vel.x = x;
    vel.y = y;
    vel.z = z;
  }
  else
  {
    op = &origin;
    if (gUnderwater == 0)
  {
    Vec662B4 *in = &dir;
    m = D_80075598.matrix;
    vel.x = (in->y * m[0][1]) + (in->z * m[0][2]);
    vel.y = (in->y * m[1][1]) + (in->z * m[1][2]);
    vel.z = (in->y * m[2][1]) + (in->z * m[2][2]);
  }
  else
  {
    Vec662B4 *in = &dir;
    origin = gCamera.position;
    origin.x -= *((f32 *) 0x20DEE8);
    m = matrix;
    func_8023B714(op, m, gCamera.rotation);
    vel.x = ((in->x * m[0][0]) + (in->y * m[0][1])) + (in->z * m[0][2]);
    vel.y = ((in->x * m[1][0]) + (in->y * m[1][1])) + (in->z * m[1][2]);
    vel.z = ((in->x * m[2][0]) + (in->y * m[2][1])) + (in->z * m[2][2]);
  }
  }
  if (!(gCameraMotion.entries[gCameraMotion.index].flags & 0x20))
  {
    gTraceMode = 3;
    if (D_800458F0 != 0)
    {
      trace_sweep(&gCamera, &pos, 1.0f);
    }
    else
    {
      trace_sweep(gCameraPos, &pos, 1.0f);
    }
    if (gSweepState.active != 0)
    {
      pos.x = gSweepState.position.x;
      pos.y = gSweepState.position.y;
      pos.z = gSweepState.position.z;
    }
  }
  result = spawn_effect_at(&pos, &vel, gCameraEffectDef, 0, 0, 0);
  if (gEffectState[arg0 + 0x48] == 0)
  {
    play_indexed_sound(gCameraPos, 0x21);
  }
  if (result != 0)
  {
 do { if ((D_80075508[arg0]) == 0) { D_80075508[arg0] = play_sound_at((s32) gCameraPos, 0x7F, D_216C08); } func_8026B618(arg0, 1); } while (0);
    func_8026B718(arg0, -1);
    queue_camera_command(3, 2.0f, 1.0f, 0.0f);
  }
  if ((get_state_value(7) == 0) && (func_80108B30() == 0))
  {
    func_80109DB4(1);
  }
}

