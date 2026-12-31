s32 random_next();
void start_motion(void *, void *, s32, s32, s32, s32);
extern char gCameraMotion[];
extern char gCamera[];
inline static int inline_fn(int arg0)
{
  return arg0;
}

/**
 * Picks a random underwater camera motion (IDs 0x2D-0x2F) via random_next() % 3 and starts it on the
 * camera motion track.
 */
void start_random_underwater_motion(void)
{
  s32 motionChoice = inline_fn(random_next() % 3);
  switch (motionChoice) {
    case 0:
      start_motion(gCamera, gCameraMotion, 0x2D, 0, 0x14, 2);
      break;
    case 1:
      start_motion(gCamera, gCameraMotion, 0x2E, 0, 0x14, 2);
      break;
    case 2:
    default:
      start_motion(gCamera, gCameraMotion, 0x2F, 0, 0x14, 2);
      break;
  }
}

