typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3;
typedef struct 
{
  u8 pad00[0x18];
  s16 unk18;
  u8 pad1A[0x1A];
} S_D_209890;
void func_8010A05C();
void func_8010BB8C();
void func_80231DC8(f32, f32, f32);
void func_8023934C();
void update_input_state(s32 *);
void func_80242BDC();
void func_8025349C();
void func_802534B0();
void func_8025C2B0();
void func_802610F4();
void func_80274CD0(S_D_209890 *);
void set_active_model();
extern S_D_209890 gLevels[];
extern s32 gActiveModelId;
extern s32 gInputPressed;
extern s32 D_800305B0;
extern s32 gInputRingIndex;
extern s32 D_800305F8;
extern u16 D_8003120E;
extern u8 gContacts[];
extern s32 D_800458F0;
extern s32 D_8005276C;
extern s32 gFrameTicks;
extern s32 gObjectList;
extern Vec3 *gView;
extern s32 gLevelId;
extern s32 gInputHistory[];
extern s32 D_80074BF0;
extern s32 gCameraModeIndex;
extern S_D_80075568_Layout gCamera;
extern s32 D_8007AF94;
extern u16 D_8007AFB4;
extern s32 D_8007B000;
extern Vec3 gPrevCameraPos;
extern u8 D_8007DB7E;
void update_frame_phase1(void)
{
  Vec3 step;
  Vec3 pos;
  f32 n;
  s32 i;
  s32 count;
  u8 *flags;
  if (D_800305F8 == 1)
  {
    func_8025C2B0();
  }
  if (((D_800305B0 == 0) && (D_8005276C >= 5)) && (D_800458F0 == 0))
  {
    if (D_8007DB7E == 0)
    {
      D_800305B0 = 1;
    }
  }
  D_8007AFB4 = D_8003120E;
  if (D_8007B000 > D_8007AF94)
  {
    D_8007AF94 = D_8007B000;
  }
  D_8007B000 = 0;
  gInputRingIndex = (gInputRingIndex + 1) % 10;
  gInputHistory[gInputRingIndex] = gInputPressed;
 do { update_input_state(&gInputHistory[gInputRingIndex]); set_active_model(gObjectList, gActiveModelId, 0); func_80242BDC(); if (((gCameraModeIndex == 2) || (gCameraModeIndex == 5)) || (gCameraModeIndex == 4)) { func_80231DC8(gView->x, gView->y, gView->z); } else { count = gFrameTicks; if (count > 0) { step.x = (gCamera.pos.x - gPrevCameraPos.x) / (f32)count; step.y = (gCamera.pos.y - gPrevCameraPos.y) / (f32)count; step.z = (gCamera.pos.z - gPrevCameraPos.z) / (f32)count; pos = gPrevCameraPos; for (i = 0; i < gFrameTicks; i++) { pos.x += step.x; pos.y += step.y; pos.z += step.z; func_80231DC8(pos.x, pos.y, pos.z); } } else { func_80231DC8(gCamera.pos.x, gCamera.pos.y, gCamera.pos.z); } } func_802534B0(); if (gLevels[gLevelId].unk18 != 0) { func_80274CD0(gLevels); } func_8010A05C(); func_8025349C(); func_8023934C(D_80074BF0); flags = gContacts; if ((*((s32 *) (flags + 0x108))) != 0) { gCamera.pos.y += *((f32 *) 0x20A198); } func_802610F4(gActiveModelId); } while (0);
  func_8010BB8C();
  if ((*((s32 *) (flags + 0x108))) != 0)
  {
    gCamera.pos.y -= *((f32 *) 0x20A19C);
  }
}

