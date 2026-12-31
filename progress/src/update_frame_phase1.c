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
void update_level_music();
void update_area_entry_at_camera();
void process_level_zones_at_point(f32, f32, f32);
void call_linked_list_callbacks();
void update_input_state(s32 *);
void update_object_zone_triggers();
void clear_pending_camera_water();
void apply_camera_water_level();
void setup_level_camera_and_actors();
void update_active_model_actor_lists();
void update_pending_node_goal(S_D_209890 *);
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
extern s32 gOverlayEffectAngle;
extern s32 gFrameTicks;
extern s32 gObjectList;
extern Vec3 *gView;
extern s32 gLevelId;
extern s32 gInputHistory[];
extern s32 gLevelObjectListHead;
extern s32 gCameraModeIndex;
extern S_D_80075568_Layout gCamera;
extern s32 D_8007AF94;
extern u16 gLineOfSightTraceBudget;
extern s32 D_8007B000;
extern Vec3 gPrevCameraPos;
extern u8 D_8007DB7E;
/**
 * Phase 1 of the per-frame update (called by the frame dispatcher with gUpdateFlags=1). Advances the
 * 10-entry input-history ring and updates input, the active model and camera-area objects, then tests
 * level zones along the camera path: from gView for camera modes 2/4/5, otherwise interpolated from
 * the previous camera position to the current one over gFrameTicks substeps. Finally updates
 * water/level helpers and nudges camera Y by a ROM float constant while the contact-list word at
 * +0x108 is nonzero.
 */
void update_frame_phase1(void)
{
  Vec3 cameraStep;
  Vec3 interpolatedPos;
  f32 n;
  s32 substep;
  s32 tickCount;
  u8 *contacts;
  if (D_800305F8 == 1)
  {
    setup_level_camera_and_actors();
  }
  if (((D_800305B0 == 0) && (gOverlayEffectAngle >= 5)) && (D_800458F0 == 0))
  {
    if (D_8007DB7E == 0)
    {
      D_800305B0 = 1;
    }
  }
  gLineOfSightTraceBudget = D_8003120E;
  if (D_8007B000 > D_8007AF94)
  {
    D_8007AF94 = D_8007B000;
  }
  D_8007B000 = 0;
  gInputRingIndex = (gInputRingIndex + 1) % 10;
  gInputHistory[gInputRingIndex] = gInputPressed;
 do { update_input_state(&gInputHistory[gInputRingIndex]); set_active_model(gObjectList, gActiveModelId, 0); update_object_zone_triggers(); if (((gCameraModeIndex == 2) || (gCameraModeIndex == 5)) || (gCameraModeIndex == 4)) { process_level_zones_at_point(gView->x, gView->y, gView->z); } else { tickCount = gFrameTicks; if (tickCount > 0) { cameraStep.x = (gCamera.pos.x - gPrevCameraPos.x) / (f32)tickCount; cameraStep.y = (gCamera.pos.y - gPrevCameraPos.y) / (f32)tickCount; cameraStep.z = (gCamera.pos.z - gPrevCameraPos.z) / (f32)tickCount; interpolatedPos = gPrevCameraPos; for (substep = 0; substep < gFrameTicks; substep++) { interpolatedPos.x += cameraStep.x; interpolatedPos.y += cameraStep.y; interpolatedPos.z += cameraStep.z; process_level_zones_at_point(interpolatedPos.x, interpolatedPos.y, interpolatedPos.z); } } else { process_level_zones_at_point(gCamera.pos.x, gCamera.pos.y, gCamera.pos.z); } } apply_camera_water_level(); if (gLevels[gLevelId].unk18 != 0) { update_pending_node_goal(gLevels); } update_level_music(); clear_pending_camera_water(); call_linked_list_callbacks(gLevelObjectListHead); contacts = gContacts; if ((*((s32 *) (contacts + 0x108))) != 0) { gCamera.pos.y += *((f32 *) 0x20A198); } update_active_model_actor_lists(gActiveModelId); } while (0);
  update_area_entry_at_camera();
  if ((*((s32 *) (contacts + 0x108))) != 0)
  {
    gCamera.pos.y -= *((f32 *) 0x20A19C);
  }
}

