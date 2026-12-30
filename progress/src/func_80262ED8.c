extern char D_80030C6C[];
void set_active_model(void *, void *, s32);
void update_camera_mode0(void *);
void func_802630C8(void *);
void func_8026304C(void *);
void dispatch_camera_update(void);
void func_80263CB0(void *);
void update_camera_mode5(void *);
void updateCameraShot(void *);
void refresh_view_camera_matrices(void *);
void func_8021F064(void);
extern void *gObjectList;
extern void *gActiveModelId;
extern f32 D_80030C70;
extern s32 gCameraSnapFrames;
extern char D_80030C68[];
extern void *D_0020DD40[];
extern volatile s32 gCameraModeIndex;
extern void *gMode0Camera;
extern void *D_80074F70;
extern void *D_800751C8;
extern void *D_800753E8;
extern void *D_80075078;
extern void *D_80074E68;
void func_80262ED8(void)
{
  f32 fv;
  s32 mode;
  static void *dummy[] = {&&Lcase0, &&Lcase1, &&Lcase2, &&Lcase3, &&Lcase4, &&Lcase5, &&Lcase6, &&Lcase7};
  set_active_model(gObjectList, gActiveModelId, 0);
  fv = *(f32 *)0x0020DD38;
  if (gCameraSnapFrames != 0)
  {
    fv = *(f32 *)0x0020DD3C;
  }
  *(volatile f32 *)((char *)&D_80030C6C) = fv;
  *(volatile f32 *)&D_80030C70 = fv;
  mode = gCameraModeIndex;
  if ((u32)mode < 8U)
  {
    goto *D_0020DD40[mode];
  }
  goto Lskip;
Lcase0:
  update_camera_mode0(&gMode0Camera);
  refresh_view_camera_matrices(&gMode0Camera);
  goto Lskip;
Lcase1:
  func_802630C8(&D_80074F70);
  refresh_view_camera_matrices(&D_80074F70);
  goto Lskip;
Lcase2:
  func_8026304C(&D_800751C8);
  refresh_view_camera_matrices(&D_800751C8);
  goto Lskip;
Lcase3:
  dispatch_camera_update();
  goto Lskip;
Lcase4:
  func_80263CB0(&D_800753E8);
  refresh_view_camera_matrices(&D_800753E8);
  goto Lskip;
Lcase5:
  update_camera_mode5(&D_80075078);
  refresh_view_camera_matrices(&D_80075078);
  goto Lskip;
Lcase6:
  updateCameraShot(&D_80074E68);
  refresh_view_camera_matrices(&D_80074E68);
  goto Lskip;
Lcase7:
  goto Lskip;
Lskip:
  if (gCameraSnapFrames != 0)
  {
    --gCameraSnapFrames;
  }
  func_8021F064();
}

