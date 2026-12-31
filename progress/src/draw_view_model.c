#define GCMD(a, b) { GfxDLPair *_g = gDisplayListPosLayer0++; _g->w0 = (a); _g->w1 = (b); }
typedef struct
{
  u32 w0;
  u32 w1;
} GfxDLPair;
typedef struct
{
  f32 x;
  f32 y;
  f32 z;
  u8 pad[0x30];
  f32 pos[3];
} ViewObject;
typedef struct
{
  u8 pad0[0x1C];
  f32 unk1C;
  u8 pad20[4];
  f32 x;
  f32 y;
  f32 z;
  u8 pad30[4];
  f32 matrix[19];
  s32 unk80;
} ViewDrawState;
typedef struct
{
  u8 pad0[0x18];
  u8 *bits;
} LevelSectorFlags;
extern s32 gLoadedObject;
extern s32 gActiveModelId;
extern s32 gViewSectorIndex;
extern s32 gViewModelActive;
extern GfxDLPair *gDisplayListPosLayer0;
extern s32 gViewSectorIndex;
extern LevelSectorFlags *gCurrentLevel;
extern s32 gObjectList;
extern u8 *gView;
extern ViewDrawState gViewModelState;
extern u8 gFreezeUpdates;
extern f32 D_20E1D4;
void set_active_model(s32, s32, s32);
unsigned int get_sector_at_point(void *);
s32 build_view_matrix_4x4(void *, void *);
void *alloc_fixed_matrix(void);
void convert_float_matrix_to_fixed(void *, void *);
void update_object_rotation_matrix(ViewDrawState *);
void push_view_matrix(void *);
void multiply_3x4_matrices(void *, void *, void *);
void draw_model_with_view_matrix(ViewDrawState *, s32);
void pop_view_matrix(void *);

/**
 * Draws the view model when updates are not frozen: selects the active
 * model, finds the view object's level sector and checks its bit in the
 * level's sector flags, builds a 4x4 float matrix from the view matrix and
 * converts it to fixed point, emits display-list commands around setting
 * up gViewModelState from the view position (advancing its unk1C field by a ROM
 * float constant), combines the view matrix into gViewModelState's matrix, draws
 * the model with that matrix, then pops the view matrix and emits the
 * closing display-list commands.
 */
void draw_view_model(void)
{
  f32 mf[4][4];
  void *fixedMatrix;
  if ((gViewModelActive != 0) && (gFreezeUpdates == 0))
  {
    set_active_model(gObjectList, gActiveModelId, 0);
    gViewSectorIndex = get_sector_at_point(gView);
    if ((gCurrentLevel->bits[gViewSectorIndex >> 3] >> (gViewSectorIndex & 7)) & 1)
    {
      if (build_view_matrix_4x4(gView + 0x3C, mf))
      {
        fixedMatrix = alloc_fixed_matrix();
        if (fixedMatrix != 0)
        {
          convert_float_matrix_to_fixed(mf, fixedMatrix);
          GCMD(0xD9FFFFFF, 0x200004);
          GCMD(0xE200001C, 0x0F0A4000);
          gViewModelState.x = ((ViewObject *) gView)->x;
          gViewModelState.y = ((ViewObject *) gView)->y;
          gViewModelState.z = ((ViewObject *) gView)->z;
          gViewModelState.unk1C += *((f32 *) 0x20E1D4);
          update_object_rotation_matrix(&gViewModelState);
          push_view_matrix(gView + 0x3C);
          multiply_3x4_matrices(gView + 0x3C, gViewModelState.matrix, gView + 0x3C);
          gLoadedObject = gViewModelState.unk80;
          draw_model_with_view_matrix(&gViewModelState, 1);
          pop_view_matrix(gView + 0x3C);
          GCMD(0xE7000000, 0);
          GCMD(0xD9FFFFFF, 1);
        }
      }
    }
  }
}
