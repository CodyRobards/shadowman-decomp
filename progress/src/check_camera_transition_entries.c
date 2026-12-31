s32 play_sound();
s32 set_flag();
s32 flag_is_set();
s32 spawn_center_flash_particle();
extern u32 D_80030BCC;
extern char gTransitionRadiusSq[];
extern s32 D_800458F0;
extern s32 gLevelId[3];
extern char gCamera[];
extern char gEntryTotals[];
/**
 * Level-transition trigger check, called from the main update. Returns early if D_800458F0 is set.
 * Maps gLevelId[0] to a small index (0x10->0, 0x11->1, 0x12->2, 0x13->3, other values unchanged), then
 * scans 15 entries at gTransitionRadiusSq+4 with stride 0x20 (position @+0/+4/+8, level @+0xC, flag id
 * @+0x10, radiusSq @+0x14, value byte @+0x1F). For entries matching the level, it compares the camera
 * position (gCamera+0x24) with the entry position (dy doubled for index 0xB, scaled by the constant at
 * 0x218164 for index 2). Inside the radius: first entry sets the flag, spawns the screen-centre flash
 */
void check_camera_transition_entries(void)
{
  s32 *camera;
  s32 *cameraBase;
  s32 *entryTotals;
  f32 dx;
  f32 dz;
  f32 dy;
  s32 levelIndex;
  u32 entryIndex;
  void *entry;
  if (D_800458F0 != 0)
  {
    return;
  }
  levelIndex = gLevelId[0];
  switch (levelIndex)
  {
    case 0x11:
      levelIndex = 1;
      break;

    case 0x12:
      levelIndex = 2;
      break;

    case 0x13:
      levelIndex = 3;
      break;

    case 0x10:
      levelIndex = 0;
      break;

    default:
      break;

  }

  entryIndex = 0;
  cameraBase = gCamera;
  camera = cameraBase;
  entryTotals = gEntryTotals;
  entry = ((u8 *) gTransitionRadiusSq) + 4;
  __repair_rows:
  {
 do { if ((*((s32 *) (((char *) entry) + 0xC))) == levelIndex) { dy = (*((f32 *) (((char *) camera) + 0x28))) - (*((f32 *) (((char *) entry) + 4))); dx = (*((f32 *) (((char *) camera) + 0x24))) - (*((f32 *) (((char *) entry) + 0))); dz = (*((f32 *) (((char *) camera) + 0x2C))) - (*((f32 *) (((char *) entry) + 8))); if (levelIndex == 0xB) { dy *= 2.0f; } if (levelIndex == 2) { dy *= *((f32 *) 0x218164); } if ((((dx * dx) + (dy * dy)) + (dz * dz)) < (*((f32 *) (((char *) entry) + 0x14)))) { if (flag_is_set(*((s32 *) (((char *) entry) + 0x10))) == 0) { set_flag(*((s32 *) (((char *) entry) + 0x10))); spawn_center_flash_particle(); play_sound(0xF1, ((s8 *) camera) + 0x24, 0); *((u8 *) (((char *) entryTotals) + 1)) = (u8) (*((u8 *) (((char *) entry) + 0x1F))); } D_80030BCC = entryIndex; } } do { entryIndex += 1; entry += 0x20; } while (0); } while (0);
  }

  if (entryIndex < 0xFU)
  {
    goto __repair_rows;
  }
}

