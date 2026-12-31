extern char gCameraRotRate[];
void set_active_model(void *, void *, s32);
void update_camera_mode0(void *);
void update_orbit_camera(void *);
void update_camera_mode2(void *);
void dispatch_camera_update(void);
void update_camera_mode4(void *);
void update_camera_mode5(void *);
void update_camera_shot(void *);
void refresh_view_camera_matrices(void *);
void rebuild_view_projection_matrices(void);
extern void *gObjectList;
extern void *gActiveModelId;
extern f32 gCameraPosRate;
extern s32 gCameraSnapFrames;
extern char D_80030C68[];
extern void *D_0020DD40[];
extern volatile s32 gCameraModeIndex;
extern void *gMode0Camera;
extern void *gMode1Camera;
extern void *gMode2Camera;
extern void *gMode4Camera;
extern void *gMode5Camera;
extern void *gMode6Camera;
/**
 * Per-frame camera dispatch: selects the active-model pair, writes this frame's camera smoothing rates
 * (the snap rate while gCameraSnapFrames runs, otherwise the normal rate), runs the update for the
 * camera mode in gCameraModeIndex 0-6 and refreshes that camera's view matrices, counts down snap
 * frames, then rebuilds the view/projection matrices.
 */
void update_active_camera(void)
{
  f32 cameraRate;
  s32 cameraMode;
  static void *dummy[] = {&&Lcase0, &&Lcase1, &&Lcase2, &&Lcase3, &&Lcase4, &&Lcase5, &&Lcase6, &&Lcase7};
  set_active_model(gObjectList, gActiveModelId, 0);
  cameraRate = *(f32 *)0x0020DD38;
  if (gCameraSnapFrames != 0)
  {
    cameraRate = *(f32 *)0x0020DD3C;
  }
  *(volatile f32 *)((char *)&gCameraRotRate) = cameraRate;
  *(volatile f32 *)&gCameraPosRate = cameraRate;
  cameraMode = gCameraModeIndex;
  if ((u32)cameraMode < 8U)
  {
    goto *D_0020DD40[cameraMode];
  }
  goto Lskip;
Lcase0:
  update_camera_mode0(&gMode0Camera);
  refresh_view_camera_matrices(&gMode0Camera);
  goto Lskip;
Lcase1:
  update_orbit_camera(&gMode1Camera);
  refresh_view_camera_matrices(&gMode1Camera);
  goto Lskip;
Lcase2:
  update_camera_mode2(&gMode2Camera);
  refresh_view_camera_matrices(&gMode2Camera);
  goto Lskip;
Lcase3:
  dispatch_camera_update();
  goto Lskip;
Lcase4:
  update_camera_mode4(&gMode4Camera);
  refresh_view_camera_matrices(&gMode4Camera);
  goto Lskip;
Lcase5:
  update_camera_mode5(&gMode5Camera);
  refresh_view_camera_matrices(&gMode5Camera);
  goto Lskip;
Lcase6:
  update_camera_shot(&gMode6Camera);
  refresh_view_camera_matrices(&gMode6Camera);
  goto Lskip;
Lcase7:
  goto Lskip;
Lskip:
  if (gCameraSnapFrames != 0)
  {
    --gCameraSnapFrames;
  }
  rebuild_view_projection_matrices();
}

