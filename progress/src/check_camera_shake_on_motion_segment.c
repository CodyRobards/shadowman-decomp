typedef struct 
{
  int x;
  int y;
  int z;
} V3;
extern char *gActor;
extern char *gActorObject4;
int shake_camera_on_segment_contact(V3 *, void *, f32);
void transform_motion_point(int, int, V3 *, V3 *);
/**
 * Recomputes motion point 4 from the current actor's motion data at gActor+0x10C. If the type-4 actor
 * object's shake-latch byte at +0x66 is clear, tests the segment from that point to the stored point
 * at +0x150 against the camera (radius 25.0f) and latches the flag on contact, causing a camera shake.
 * Finally stores the recomputed point at +0x150 for the next call.
 */
volatile unsigned long long check_camera_shake_on_motion_segment(void)
{
  V3 originPoint;
  V3 motionPoint;
  originPoint.x = 0;
  originPoint.y = 0;
  originPoint.z = 0;
  transform_motion_point(*((int *) (gActor + 0x10C)), 4, &originPoint, &motionPoint);
  if ((*((u8 *) (gActorObject4 + 0x66))) == 0)
  {
    if (shake_camera_on_segment_contact(&motionPoint, gActorObject4 + 0x150, 25.0f) & 0xFF)
    {
      *((u8 *) (gActorObject4 + 0x66)) = 1;
    }
  }
  *((V3 *) (gActorObject4 + 0x150)) = motionPoint;
}

