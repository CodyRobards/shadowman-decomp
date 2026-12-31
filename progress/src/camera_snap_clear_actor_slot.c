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
 * Camera-snap reset dispatched through a table (no direct callers): sets gCameraSnapFrames to 2,
 * copies one global counter to another, clears actor slot 1, decrements actor instance 0x17 and writes
 * -1 into two s16 slots at +6/+0xA of gSlotActorSaveRecord, transforms the fixed vector at D_218584 by the
 * camera matrix into a stack vector (result unused), then calls maybe_spawn_id27_object.
 */
void camera_snap_clear_actor_slot(void)
{
  Vec3Raw sourceVector;
  u8 zeroedOffset[0x10];
  f32 transformedVector[3];
  f32 sourceZ;
  f32 sourceY;
  void *cameraMatrix;
  char *vectorBytes;
  sourceVector = *((Vec3Raw *) D_218584);
  set_mem(zeroedOffset, 0, 0xC);
  gCameraSnapFrames = 2;
  gCameraSlotCounter = gSavedCameraSlotCounter;
  set_slot_actor(-1, 1);
  decrement_actor_instance_count(0x17);
  vectorBytes = gSlotActorSaveRecord;
  *((s16 *) (vectorBytes + 10)) = -1;
  *((s16 *) (vectorBytes + 6)) = -1;
  cameraMatrix = ((char *)&gCameraMatrix);
  vectorBytes = (char *) (&sourceVector);
  sourceY = *((f32 *) (vectorBytes + 4));
  sourceZ = *((f32 *) (vectorBytes + 8));
  transformedVector[0] = ((sourceVector.x * (*((f32 *) cameraMatrix))) + (sourceY * (*((f32 *) (((char *) cameraMatrix) + 4))))) + (sourceZ * (*((f32 *) (((char *) cameraMatrix) + 8))));
  transformedVector[1] = ((sourceVector.x * (*((f32 *) (((char *) cameraMatrix) + 0xC)))) + (sourceY * (*((f32 *) (((char *) cameraMatrix) + 0x10))))) + (sourceZ * (*((f32 *) (((char *) cameraMatrix) + 0x14))));
  transformedVector[2] = ((sourceVector.x * (*((f32 *) (((char *) cameraMatrix) + 0x18)))) + (sourceY * (*((f32 *) (((char *) cameraMatrix) + 0x1C))))) + (sourceZ * (*((f32 *) (((char *) cameraMatrix) + 0x20))));
  maybe_spawn_id27_object();
}

