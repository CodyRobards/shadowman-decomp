typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} AimVec3;
typedef struct
{
  AimVec3 pos;
  u8 pad[0x30];
  u8 viewMatrix[4]; /* first float of the 3x4 view matrix at +0x3C */
} ViewSweepSource;
typedef struct
{
  u8 pad[0x80];
  AimVec3 hitPoint;
} SweepHitState;
void draw_loaded_object_quad(f32, f32, f32, f32, u8, s32, void *);
void transform_vec3(void *, void *, void *);
void trace_sweep(void *, void *, f32);
void dispatch_flagged_object_callbacks(s32, void *);
s32 acquire_object(s32);
extern u8 D_2A290C[];
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s32 gLoadedObject;
extern u8 gAimSweepHitSkeleton;
extern u8 D_80036BD0[];
extern ViewSweepSource *gView;
extern SweepHitState gSweepState;
extern s32 gTraceMode;
extern u8 D_8007BAD8[];
extern AimVec3 gAimSweepStart;
extern AimVec3 gAimTargetPoint;
extern AimVec3 gAimSweepEnd;

/**
 * Alt-view aim update, called from the camera update while gAltViewActive.
 * Transforms the stored aim direction by the view matrix to get the sweep
 * end from the camera position, runs a mode-3 collision sweep (radius 1)
 * along it, saves the sweep endpoints, and copies the sweep hit point into
 * gAimTargetPoint. It then refreshes the active-object lists and, if object
 * 0x35 loads, draws it as a marker at the centre of the screen.
 */
void update_aim_sweep_and_marker(void)
{
  AimVec3 sweepStart;
  AimVec3 sweepEnd;
  sweepStart = gView->pos;
  transform_vec3(D_80036BD0, &sweepEnd, gView->viewMatrix);
  gTraceMode = 3;
  sweepEnd.x += sweepStart.x;
  sweepEnd.y += sweepStart.y;
  sweepEnd.z += sweepStart.z;
  trace_sweep(&sweepStart, &sweepEnd, 1.0f);
  gAimSweepStart = sweepStart;
  gAimSweepEnd = sweepEnd;
  gAimSweepHitSkeleton = 0;
  gAimTargetPoint.x = gSweepState.hitPoint.x;
  gAimTargetPoint.y = gSweepState.hitPoint.y;
  gAimTargetPoint.z = gSweepState.hitPoint.z;
  dispatch_flagged_object_callbacks(1, D_2A290C);
  gLoadedObject = acquire_object(0x35);
  if (gLoadedObject != 0)
  {
    u16 width = gScreenWidth;
    u16 height = gScreenHeight;
    f32 scale = *((f32 *) 0x216064);
    f32 centerX = (f32)(width >> 1);
    f32 centerY = (f32)(height >> 1);
    f32 markerScale = scale;
    draw_loaded_object_quad(centerX, centerY, markerScale, scale, (gAimSweepHitSkeleton) ? (2) : (1), 0x46, D_8007BAD8);
  }
}
