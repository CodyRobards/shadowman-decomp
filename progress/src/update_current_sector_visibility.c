s32 get_sector_at_point(void *);
void func_8025CF70(void *, void *);
void set_active_model(s32, s32, s32);
extern s32 gRegionVisibleBits;
extern s32 gActiveModelId;
extern s32 gViewSectorIndex;
extern char *gCurrentLevel;
extern s32 gObjectList;
extern char *gView;
inline static float inline_fn(float arg0, f32 arg1, f32 arg2)
{
  return arg0 + (arg1 * arg2);
}

/**
 * Updates sector visibility for the current view each frame: selects the active model, finds the
 * sector containing the view point (record stride 0x28 in the table at gCurrentLevel+8) and stores its
 * index in gViewSectorIndex. If the view is farther from the sector centre than its radius field
 * (+0x1E, plus a constant margin) squared, gRegionVisibleBits is cleared; otherwise it receives the
 * sector's visibility bits at +0x20.
 */
void update_current_sector_visibility(void)
{
  f32 distSq;
  f32 dy;
  f32 dz;
  f32 radius;
  s32 sectorIndex;
  char *sector;
  set_active_model(gObjectList, gActiveModelId, 0);
  sectorIndex = get_sector_at_point(gView);
  sector = (*((char **) (gCurrentLevel + 8))) + (sectorIndex * 0x28);
  distSq = (f32) (*((s16 *) (sector + 0x18)));
  distSq = distSq - (*((f32 *) (gView + 0x30)));
  dy = ((f32) (*((s16 *) (sector + 0x1A)))) - (*((f32 *) (gView + 0x34)));
  dz = ((f32) (*((s16 *) (sector + 0x1C)))) - (*((f32 *) (gView + 0x38)));
  distSq = inline_fn(inline_fn(distSq * distSq, dy, dy), dz, dz);
  radius = ((f32) (*((u16 *) (sector + 0x1E)))) + (*((f32 *) 0x20A194));
  gViewSectorIndex = sectorIndex;
  if ((radius * radius) < distSq)
  {
    gRegionVisibleBits = 0;
  }
  else
  {
    gRegionVisibleBits = *((s32 *) (sector + 0x20));
  }
}


