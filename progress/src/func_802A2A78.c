typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V3_2A78;
typedef struct 
{
  V3_2A78 pos;
  u8 pad[0x30];
  u8 unk3C[4];
} C_2A78;
typedef struct 
{
  u8 pad[0x80];
  V3_2A78 unk80;
} G_2A78;
void draw_loaded_object_quad(f32, f32, f32, f32, u8, s32, void *);
void transform_vec3(void *, void *, void *);
void trace_sweep(void *, void *, f32);
void func_80266C04(s32, void *);
s32 acquireObject(s32);
extern u8 D_2A290C[];
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s32 gLoadedObject;
extern u8 D_80036B18;
extern u8 D_80036BD0[];
extern C_2A78 *gView;
extern G_2A78 gSweepState;
extern s32 gTraceMode;
extern u8 D_8007BAD8[];
extern V3_2A78 D_8007BAE8;
extern V3_2A78 gAimTargetPoint;
extern V3_2A78 D_8007BBC0;
inline static u16 inline_fn(u16 arg0, int arg1)
{
  return arg0 >> arg1;
}

void func_802A2A78(void)
{
  V3_2A78 start;
  V3_2A78 end;
  start = gView->pos;
  transform_vec3(D_80036BD0, &end, gView->unk3C);
  gTraceMode = 3;
  end.x += start.x;
  end.y += start.y;
  end.z += start.z;
  trace_sweep(&start, &end, 1.0f);
  D_8007BAE8 = start;
  D_8007BBC0 = end;
  D_80036B18 = 0;
  gAimTargetPoint.x = gSweepState.unk80.x;
  gAimTargetPoint.y = gSweepState.unk80.y;
  gAimTargetPoint.z = gSweepState.unk80.z;
  func_80266C04(1, D_2A290C);
  gLoadedObject = acquireObject(0x35);
  if (gLoadedObject != 0)
  {
    u16 width = gScreenWidth;
    u16 height = gScreenHeight;
    f32 scale = *((f32 *) 0x216064);
    f32 w = (f32)(width >> 1);
    f32 h = (f32)(height >> 1);
    f32 scale2 = scale;
    draw_loaded_object_quad(w, h, scale2, scale, (D_80036B18) ? (2) : (1), 0x46, D_8007BAD8);
  }
}

