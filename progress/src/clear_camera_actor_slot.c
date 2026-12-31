extern char gCameraMatrix[];
extern short gBeamVoicePlayer1;
extern short D_80075F5C;
s32 set_mem();
s32 set_slot_actor();
s32 decrement_actor_instance_count();
s32 maybe_spawn_id27_object();
extern char D_218584[];
extern s32 gCameraSnapFrames;
extern s32 gCameraSlotCounter;
extern s32 gSavedCameraSlotCounter;
extern char gCameraTransform[];
extern char gSlotActorSaveRecord[];
typedef struct { f32 x; s32 y; s32 z; } Vec3Raw;
/**
 * Clear actor slot 0 for a camera snap: reset the snap frame counter, copy the saved camera counter,
 * clear the slot actor and decrement actor instance 0x17, and clear this slot's saved actor ids. It
 * also transforms a fixed source vector by the camera matrix into a local (result unused by later
 * code) and then may spawn the id-27 object.
 */
void clear_camera_actor_slot(void)
{
  Vec3Raw sourceVec;
  u8 scratchBuffer[0x10];
  f32 transformedVec[3];
  f32 sourceZ;
  f32 sourceY;
  void *cameraMatrix;
  char *bytePtr;
  sourceVec = *((Vec3Raw *) D_218584);
  set_mem(scratchBuffer, 0, 0xC);
  gCameraSnapFrames = 2;
  gCameraSlotCounter = gSavedCameraSlotCounter;
  set_slot_actor(-1, 0);
  decrement_actor_instance_count(0x17);
  bytePtr = gSlotActorSaveRecord;
  *((s16 *) (bytePtr + 8)) = -1;
  *((s16 *) (bytePtr + 4)) = -1;
  cameraMatrix = ((char *)&gCameraMatrix);
  bytePtr = (char *) (&sourceVec);
  sourceY = *((f32 *) (bytePtr + 4));
  sourceZ = *((f32 *) (bytePtr + 8));
  transformedVec[0] = ((sourceVec.x * (*((f32 *) cameraMatrix))) + (sourceY * (*((f32 *) (((char *) cameraMatrix) + 4))))) + (sourceZ * (*((f32 *) (((char *) cameraMatrix) + 8))));
  transformedVec[1] = ((sourceVec.x * (*((f32 *) (((char *) cameraMatrix) + 0xC)))) + (sourceY * (*((f32 *) (((char *) cameraMatrix) + 0x10))))) + (sourceZ * (*((f32 *) (((char *) cameraMatrix) + 0x14))));
  transformedVec[2] = ((sourceVec.x * (*((f32 *) (((char *) cameraMatrix) + 0x18)))) + (sourceY * (*((f32 *) (((char *) cameraMatrix) + 0x1C))))) + (sourceZ * (*((f32 *) (((char *) cameraMatrix) + 0x20))));
  maybe_spawn_id27_object();
}

