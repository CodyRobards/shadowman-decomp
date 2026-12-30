#define GCMD(a, b) { GfxL *_g = gDisplayListPosLayer0++; _g->w0 = (a); _g->w1 = (b); }
typedef struct 
{
  u32 w0;
  u32 w1;
} GfxL;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
  u8 pad[0x30];
  f32 pos[3];
} ActL;
typedef struct 
{
  u8 pad0[0x1C];
  f32 unk1C;
  u8 pad20[4];
  f32 x;
  f32 y;
  f32 z;
  u8 pad30[4];
  f32 unk34[19];
  s32 unk80;
} CamL;
typedef struct 
{
  u8 pad0[0x18];
  u8 *bits;
} LvlL;
extern s32 gLoadedObject;
extern s32 gActiveModelId;
extern s32 D_800305A0;
extern GfxL *gDisplayListPosLayer0;
extern s32 D_8005E6F0;
extern LvlL *gCurrentLevel;
extern s32 gObjectList;
extern u8 *gView;
extern CamL D_80075610;
extern u8 gFreezeUpdates;
extern f32 D_20E1D4;
void set_active_model(s32, s32, s32);
unsigned int func_80232908(void *);
s32 func_80222860(void *, void *);
void *alloc_fixed_matrix(void);
void convert_float_matrix_to_fixed(void *, void *);
void func_8023B094(CamL *);
void push_view_matrix(void *);
void multiply_3x4_matrices(void *, void *, void *);
void draw_model_with_view_matrix(CamL *, s32);
void pop_view_matrix(void *);
void draw_view_model(void)
{
  f32 mf[4][4];
  void *m;
  if ((D_800305A0 != 0) && (gFreezeUpdates == 0))
  {
    set_active_model(gObjectList, gActiveModelId, 0);
    D_8005E6F0 = func_80232908(gView);
    if ((gCurrentLevel->bits[D_8005E6F0 >> 3] >> (D_8005E6F0 & 7)) & 1)
    {
      if (func_80222860(gView + 0x3C, mf))
      {
        m = alloc_fixed_matrix();
        if (m != 0)
        {
          convert_float_matrix_to_fixed(mf, m);
          GCMD(0xD9FFFFFF, 0x200004);
          GCMD(0xE200001C, 0x0F0A4000);
          D_80075610.x = ((ActL *) gView)->x;
          D_80075610.y = ((ActL *) gView)->y;
          D_80075610.z = ((ActL *) gView)->z;
          D_80075610.unk1C += *((f32 *) 0x20E1D4);
          func_8023B094(&D_80075610);
          push_view_matrix(gView + 0x3C);
          multiply_3x4_matrices(gView + 0x3C, D_80075610.unk34, gView + 0x3C);
          gLoadedObject = D_80075610.unk80;
          draw_model_with_view_matrix(&D_80075610, 1);
          pop_view_matrix(gView + 0x3C);
          GCMD(0xE7000000, 0);
          GCMD(0xD9FFFFFF, 1);
        }
      }
    }
  }
}


